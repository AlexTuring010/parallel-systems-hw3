#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "timer.h"
#include <mpi.h>

int get_input(int rank);

void initialize_data(int* A, int* x, int n) {
    // Διάλεξα οι αριθμοί να είναι μεταξύ 1 και 50 αλλά αυτό το αλλάζουμε αν χρειαστεί
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i * n + j] = (rand() % 50) + 1;
        }
        x[i] = (rand() % 50) + 1;
    }
}

void matrix_vector_multiplication(int* A, int* x, int rows, int columns, long int* results) {
    for (int i = 0; i < rows; i++) {
        results[i] = 0;
        for (int j = 0; j < columns; j++) {
            results[i] += (long int)A[i * columns + j] * x[j];
        }
    }
}

int main(int argc, char* argv[]) {
    long double start, end;

    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = get_input(rank);

    // Για τεχνικούς λόγος θέλουμε n % processes να ισούται με 0
    // Η εκφώνηση επίσης το ζητάει αυτό οπότε είμαστε εντάξει!
    if(n % size != 0){
        if(rank == 0){
            printf("ERROR: n %% num_of_processes should equal 0\n");
        }
        MPI_Finalize();
        return 1;
    }

    // Η διεργασία 0 αναλαμβάνει να μετρήσει χρόνους
    if (rank == 0) {
        GET_TIME(start);
    }

    // Όπως και στην προηγούμενη άσκηση έτσι και εδώ χρησιμοποιώ flat πίνακες
    int *flatA = NULL;
    int *x = NULL;
    long int *global_results = NULL;
    
    if (rank == 0) {
        flatA = malloc(n * n * sizeof(int));
        x = malloc(n * sizeof(int));
        global_results = malloc(n * sizeof(long int));
        initialize_data(flatA, x, n);
    }

    // Αν υπάρχει μόνο μια διεργασία τρέχω έναν απλό σειριακό αλγόριθμο και τελειώνω
    if(size == 1){
        matrix_vector_multiplication(flatA, x, n, n, global_results);        
        GET_TIME(end);
        printf("\nExecution Time: %.12Lf seconds\n", end - start);
        free(flatA);
        free(x);
        free(global_results);
        MPI_Finalize();
        return 0;
    }

    // Αλλιως τρέχω παράλληλα
    int local_columns = n / size;

    int* localFlatA = malloc(local_columns * n * sizeof(int));
    int* localX = malloc(local_columns * sizeof(int));

    int *sendcounts = NULL; 
    int *displs = NULL;
    
    if(rank == 0){
        sendcounts = malloc(size * sizeof(int));
        displs = malloc(size * sizeof(int));

        int offset = 0;
        for (int i = 0; i < size; i++) {
            sendcounts[i] = local_columns;
            displs[i] = offset;
            offset += sendcounts[i];
        }
    }

    // Πρώτα μοιράζω το διάνυσμα x στις διεργασίες
    MPI_Scatterv(x, sendcounts, displs, MPI_INT, localX, local_columns, MPI_INT, 0, MPI_COMM_WORLD);

    // Για να καταλάβεις καλύτερα το παραπάνω, προτείνω να διαβάσεις αυτό: https://stackoverflow.com/a/9271753/463827
    // Το έχω εξηγήσει επίσης στην παρουσίαση της άσκησης 
    MPI_Datatype custom_type;
    MPI_Datatype resized_type;
    int block_length = local_columns; 
    int stride = n;
    int num_blocks = n;

    MPI_Type_vector(num_blocks, block_length, stride, MPI_INT, &custom_type);
    MPI_Type_create_resized(custom_type, 0, local_columns * sizeof(int), &resized_type);
    MPI_Type_commit(&resized_type);

    if (rank == 0) {
        for (int i = 0; i < size; i++) {
            sendcounts[i] = 1;
            displs[i] = i;
        }
    }

    MPI_Scatterv(flatA, sendcounts, displs, resized_type, localFlatA, local_columns * n, MPI_INT, 0, MPI_COMM_WORLD);

    // Αρχικοποιώ τον πίνακα των τοπικών αποτελεσμάτων με μηδενικά
    long int* local_results = calloc(n, sizeof(long int));

    // Κάνω τον πολλαπλασιασμό μεταξύ των τοπικών πινάκων και διανυσμάτων
    matrix_vector_multiplication(localFlatA, localX, n, local_columns, local_results);

    // Τα αποτελέσματα θα τα συλλέξω στο global_results κάνοντας reduction
    MPI_Reduce(local_results, global_results, n, MPI_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    // Εκτυπώνω τον χρόνο εκτέλεσης
    if (rank == 0) {
        GET_TIME(end);
        printf("\nExecution Time: %.12Lf seconds\n", end - start);

        // Αν είμαι σε TEST_MODE τότε ελέγχω κιόλας ότι τα αποτελέσματα είναι σωστά
        #ifdef TEST_MODE
            long int *expected_results = malloc(n * sizeof(long int));
            matrix_vector_multiplication(flatA, x, n, n, expected_results);
            for (int i = 0; i < n; i++) {
                if (global_results[i] != expected_results[i]) {
                    printf("Mismatch at index %d: expected = %ld, got = %ld\n", i, expected_results[i], global_results[i]);
                }
            }
            free(expected_results);
        #endif

        printf("\n");

        free(global_results);
        free(flatA);
        free(displs);
        free(sendcounts);
        free(x);
    }

    MPI_Type_free(&custom_type);
    MPI_Type_free(&resized_type);
    free(local_results);
    free(localFlatA);
    free(localX);

    MPI_Finalize();

    return 0;
}

int get_input(int rank) {
    int n;

    if (rank == 0) {
        printf("Enter the value of n: ");
        scanf("%d", &n);
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    return n;
}

