# Prompt
I am writing requirements for the philosophical AI-agent application whose ER model i made in the previous task (User, Agent, Relationship, Discussion, Message, Thought, Memory).

The application is not finished yet, so these are requirements for the intended system, not an existing one.

My current idea:
- The only people using the app are users who chat with the agent. Books and other information are managed by developers, so no actor should be able to change them.
- The main thing a user does is chat with the agent. The replies depend on previous usage, because the agent adapts to a person and remembers their way of talking, views on things etc. The user can't change that.
- A user can also come back to an old discussion, change language, choose what the agent may remember and delete their account. It might be good to be able to reset or stop what the agent remembers about them, but that is different from choosing how the agent talks.
- The agent might fail to answer some inappropriate topics.
- The app would probably get less than 100 people, on both pc and phone. A reply should take 30 seconds max, else it's too delayed. English is the first priority, then ukrainian and other languages.

I am not sure what should count as an actor or a use case here, and what from my ER model doesn't fit.

Don't produce the diagram yet.
List the actors and use cases you think should exist.
Say what doesn't fit my ER model from the previous task.
List the decisions i still have to make.

---

# AI answer

## Actors
- **User** is the only actor: a person who chats with the agent.
- **Not actors:** the Agent (it is the system itself, and the system is never an actor),
  the language-model provider (it never starts an interaction), and developers (they manage books and
  knowledge outside the app, so that is out of scope).
- **Generalization of actors:** with one actor there is nothing honest to generalize. "New user"
  and "returning user" are states, not roles. I would not invent a second actor just to have
  a generalization. State this in the audit and DEFENSE as a deliberate decision.

## Use cases (needs, not system actions)
| ID | Use case | Note |
|---|---|---|
| UC1 | Discuss a topic with the agent | The main use case. "Return to an old discussion" is a scenario of it, not a separate need. |
| UC2 | Choose what the agent may remember | Visibility: global / user / discussion. Extends UC1, because it happens optionally during a discussion. |
| UC3 | Make the agent forget what it knows about me | Your "reset / stop remembering". |
| UC4 | Choose my language | A user setting. |
| UC5 | Delete my account and data | Matches your cascade rule. |

"Sign in" is the one questionable candidate. It is included by the others, but it is arguably a
mechanism and not a need. Decision 3 below.

## Where this does not fit the Task 1 model
1. **`response_style` on User** contradicts your idea that the user does not choose a style. The
   agent's adaptation is user-scoped Memory. This needs a fix through the spec (remove or rename the attribute),
   not a silent diagram edit. It is a good audit finding.
2. **`language`** is ambiguous: the interface language, or the language the agent replies in? The model has one field.
3. **Forgetting** deletes user-scoped Memory rows. Messages stay, so this does not violate "messages are immutable".
   But does it also reset the mood on Relationship? The model does not say.
4. **Inappropriate topic:** an agent refusal can be a normal Message with author role "agent", so the ER model
   does not need to change. Do you also store the user's message that was refused?
5. **Dormant discussions** are derived from `last_activity_at`, so "resume" needs no new data.

## Decisions you need to make
1. Response style: remove the attribute from the model, or keep it as something the system sets?
2. Language: interface only, or also the agent's reply language?
3. Sign in: a use case that other use cases include, or left out as a mechanism?
4. Does "forget" also reset mood?
5. Is a refused message stored?
6. Which NFR wording do you want for "30 seconds max"? For example, 95% of replies within 30 s, or every reply.
