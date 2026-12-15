# Процес «Обробка повідомлення користувача»

```mermaid
stateDiagram-v2
    [*] --> Received : submitMessage from User

    Received : entry / disableInput, showWorkingIndicator, startTimer 120 s
    state previous_choice <<choice>>
    Received --> previous_choice : check the previous message
    previous_choice --> Screening : if the previous decision part is done
    previous_choice --> WaitingForPrevious : if the previous decision part still runs

    WaitingForPrevious : waits for the join of the previous message
    WaitingForPrevious --> Screening : previous message finished
    WaitingForPrevious --> Failed : timerExpired

    Screening : entry / send screenMessage to TextGenerationService
    Screening : waits for screenResult
    state screened <<choice>>
    Screening --> screened : screenResult received
    screened --> Saving : if accepted
    screened --> SavingFiltered : if rejected
    Screening --> Failed : screenError
    Screening --> Failed : timerExpired, no answer

    SavingFiltered : entry / save topic summary with filtered prefix, updateMood, save refusal message
    SavingFiltered : push filtered message and refusal to User
    SavingFiltered : exit / hideWorkingIndicator, enableInput
    SavingFiltered --> [*]

    Failed : entry / tell User the message could not be processed, message is not saved
    Failed : exit / hideWorkingIndicator, enableInput
    Failed --> [*]

    Saving : entry / updateMood, save user message, updateLastActivity, load last 20 messages and memories
    state work_fork <<fork>>
    Saving --> work_fork

    work_fork --> Generating : send generateReply to TextGenerationService
    work_fork --> Deciding : send runDecision to TextGenerationService

    Generating : waits for replyMessages
    Generating --> Delivering : replyMessages received
    Generating --> NoReply : timerExpired or generateError

    Delivering : entry / for each message save it and push it to User
    Delivering : exit / hideWorkingIndicator, enableInput
    state work_join <<join>>
    Delivering --> work_join

    NoReply : entry / push no reply notice to User
    NoReply : exit / hideWorkingIndicator, enableInput
    note right of NoReply : a late reply is discarded and never shown to the user
    NoReply --> work_join

    Deciding : waits for decision
    state memory_choice <<choice>>
    Deciding --> SavingThought : decision received
    Deciding --> DecisionSkipped : decisionError or no answer in 120 s
    SavingThought : entry / saveThought, pruneThoughts at the limit
    SavingThought --> memory_choice
    memory_choice --> SavingMemory : if decision contains a memory
    memory_choice --> DecisionDone : if no memory to save
    SavingMemory : entry / saveMemory, scope from memory_visibility
    SavingMemory --> DecisionDone
    DecisionDone --> work_join
    DecisionSkipped : thought is not saved, the reply is not affected
    DecisionSkipped --> work_join

    work_join --> [*]
```
