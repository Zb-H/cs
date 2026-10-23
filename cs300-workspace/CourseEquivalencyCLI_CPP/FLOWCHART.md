# CLI Flowchart

```mermaid
flowchart TD
    A[Start main] --> B{CSV path arguments provided?}
    B -- Yes --> C[Use supplied CSV files]
    B -- No --> D[Find default CSV files in data folder]
    C --> E[Read and validate files]
    D --> E
    E --> F{File parsed successfully?}
    F -- Yes --> G[Add CourseEquivalency objects to search engine]
    F -- No --> H[Print reason and skip file]
    G --> I{More CSV files?}
    H --> I
    I -- Yes --> E
    I -- No --> J{At least one record loaded?}
    J -- No --> K[Print error and stop]
    J -- Yes --> L[Show menu]
    L --> M{Choice}
    M -- 1 --> N[Read school and course]
    M -- 2 --> O[Read fuzzy query]
    N --> P[Score both sides of each relationship]
    O --> P
    P --> Q[Sort, keep best 50, print]
    Q --> R{Export?}
    R -- Yes --> S[Write TXT]
    R -- No --> L
    S --> L
    M -- 3 --> T[Print available schools]
    T --> L
    M -- 4 --> U[Export last results if any]
    U --> L
    M -- 5 --> V[Exit]
    M -- Invalid --> W[Show valid choices]
    W --> L
```
