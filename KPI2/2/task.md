```mermaid
erDiagram
    USER {
        int id PK
        string display_name
        string login_identity
        string language
        string response_style
        datetime created_at
    }

    AGENT {
        int id PK
        string name
        string persona "fixed after creation"
        datetime created_at
    }

    RELATIONSHIP {
        int id PK
        int user_id FK
        int agent_id FK
        int irritation
        int interest
        datetime mood_updated_at
        datetime created_at
    }

    DISCUSSION {
        int id PK
        int relationship_id FK
        string title
        string memory_visibility "global / user / discussion, default discussion"
        datetime created_at
        datetime last_activity_at
    }

    MESSAGE {
        int id PK
        int discussion_id FK
        int position
        string author_role "user / agent"
        text content
        datetime created_at
    }

    THOUGHT {
        int id PK
        int discussion_id FK
        int position
        text content
        datetime created_at
    }

    MEMORY {
        int id PK
        int agent_id FK
        int user_id FK "null = global"
        int discussion_id FK "null = not discussion-level"
        string kind
        text content
        int salience
        datetime created_at
        datetime last_accessed
    }

    USER ||--o{ RELATIONSHIP : "has"
    AGENT ||--o{ RELATIONSHIP : "has"
    RELATIONSHIP ||--o{ DISCUSSION : "contains"
    DISCUSSION ||--o{ MESSAGE : "contains"
    DISCUSSION ||--o{ THOUGHT : "contains"
    AGENT ||--o{ MEMORY : "owns"
    USER |o--o{ MEMORY : "scopes"
    DISCUSSION |o--o{ MEMORY : "scopes"
```