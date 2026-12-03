# Questions to rehearse (answers deliberately omitted)

1. What does C[i][j] represent, and how is it computed from A and B?
2. Why is Direct multiplication Θ(n³)?
3. Why does Direct perform exactly n³ scalar multiplications?
4. Why does your Direct counting model give n²(n−1) additions?
5. What changes when you use Strassen instead of the ordinary block method?
6. Why does Strassen use seven recursive products instead of eight?
7. Which ten block operations form p1 through p7, and which eight reconstruct C?
8. What is Strassen's recurrence, including its base case?
9. Why does that recurrence give Θ(n^(log₂7))?
10. How are A and B split into four blocks at each even-size call?
11. Where do the multiplication and addition/subtraction counters increase?
12. Why separate operation counting from wall-clock timing?
13. Why use `std::chrono::steady_clock`?
14. Why repeat fast multiplications and divide by the repetition count?
15. Why compile both timed methods with the same optimization flags?
16. How can Strassen use fewer operations yet be slower in your tests?
17. Which recursion, allocation, and copying costs are included in the timer?
18. Between which tested sizes does the pure Direct/Strassen total-operation crossover occur?
19. Was a pure Direct/Strassen runtime crossover observed through n = 1024?
20. What is the Hybrid cutoff, and how does it change the recursive rule?
21. Why was cutoff 64 selected, and how many times was the sweep repeated?
22. Why is the best Hybrid cutoff different from the pure Direct/Strassen crossover?
23. At which tested sizes did Hybrid beat both pure algorithms in runtime?
24. How does whole-matrix zero padding work for n = 5 or n = 9?
25. What happens at an odd recursive size such as 3 inside an n = 6 problem?
26. Why does zero padding preserve the leading n×n product?
27. Why do arithmetic operations involving padded zeros still count?
28. Why can padding methods have different operation counts but similar runtimes?
29. Why does `Matrix` use signed `long long` values?
30. Which examples and checks establish correctness, and what do they not prove?
31. Which parts of the work involved AI assistance, and what did you verify yourself?
