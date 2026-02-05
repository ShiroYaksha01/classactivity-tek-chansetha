import java.util.concurrent.*;

public class SingleThreadExecutor {
    public static void main(String[] args) {
        ExecutorService executor = Executors.newSingleThreadExecutor();

        for (int i = 1; i <= 3; i++) {
            int task = i;
            executor.execute(() ->
                System.out.println("Task " + task +
                        " running on " + Thread.currentThread().getName())
            );
        }
        executor.shutdown();
    }
}
