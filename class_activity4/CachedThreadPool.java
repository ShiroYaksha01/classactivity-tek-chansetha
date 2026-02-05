import java.util.concurrent.*;

public class CachedThreadPool {
    public static void main(String[] args) {
        ExecutorService executor = Executors.newCachedThreadPool();

        for (int i = 1; i <= 5; i++) {
            int task = i;
            executor.execute(() ->
                System.out.println("Task " + task +
                        " running on " + Thread.currentThread().getName())
            );
        }
        executor.shutdown();
    }
}
