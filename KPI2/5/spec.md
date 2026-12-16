# Специфікація архітектури
Модель описує архітектуру системи спілкування з філософським AI-агентом у вигляді UML-діаграми компонентів: модулі, інтерфейси, залежності, межу системи та зовнішні інтеграції. Детально опрацьовується UC1 «Обговорити тему з агентом»

## Обрана форма
Для опису архітектури обрано UML Component Diagram у PlantUML. Вона показує provided і required інтерфейси, залежності та межу системи, чого не дає Mermaid. PlantUML також використано в діаграмах послідовностей із Завдання 3. Джерело - component.puml, рендер - component.png

## Межі системи
Усередині межі: Web interface, ChatService, AccessService, AgentStateService, Data Access, Database
Поза межею: Користувач, TextGenerationService, Identity Provider (OAuth)
Технологічних рішень не зафіксовано

## Модулі
Web interface (UI) - вебінтерфейс у браузері: приймає повідомлення, вимикає й вмикає введення, показує індикатор роботи, відповіді, відфільтровані повідомлення та помилки
ChatService (API / Backend) - приймає запити UI, керує обробкою повідомлення за машиною станів із Завдання 4, запускає таймер на 120 секунд, викликає перевірку, генерацію й рішення, надсилає події в UI
AccessService (сервіс) - перевіряє особу користувача через зовнішній провайдер і дозволяє читати лише власні обговорення
AgentStateService (сервіс) - зберігає внутрішній стан агента: оновлює настрій у Relationship, віддає спогади потрібної видимості, зберігає Thought і Memory
Data Access - єдина точка доступу до сутностей моделі даних із Завдання 1
Database - сховище сутностей User, Agent, Relationship, Discussion, Message, Thought, Memory

## Зовнішні інтеграції
TextGenerationService - сторонній API, який ChatService викликає напряму: перевірка повідомлення, генерація відповіді, рішення агента. Сам нічого не ініціює
Identity Provider (OAuth) - зовнішній провайдер входу. Це припущення, спосіб входу ще не досліджено. Системі потрібна лише одна операція: перевірити токен і повернути користувача
Payment, SMS, Email - не використовуються, жодна вимога їх не потребує

## Інтерфейси
IChatApi - надає ChatService, вимагає Web interface. Операції: submitMessage, getDiscussion, listDiscussions, а також setMemoryVisibility (UC2), forgetMe (UC3), setLanguage (UC4), deleteAccount (UC5)
IClientEvents - надає Web interface, вимагає ChatService. Операції: pushAgentMessage, pushFiltered, pushReplyTimeout, pushError
IAccess - надає AccessService, вимагає ChatService. Операції: authenticate, checkDiscussionAccess. У діаграмах Завдання 3 цих викликів немає, вони є припущенням цієї моделі
IAgentState - надає AgentStateService, вимагає ChatService. Операції: updateMood, resetMood, getMemories, saveThought, pruneThoughts, saveMemory, forgetUserMemories
IConversationData - надає Data Access, вимагають ChatService і AgentStateService. Операції: getRelationship, createRelationship, createDiscussion, getDiscussion, saveMessage, getRecentMessages, updateLastActivity
IAgentData - надає Data Access, вимагає AgentStateService. Операції: saveThought, pruneThoughts, saveMemory, getMemories, deleteUserMemories
IUserData - надає Data Access, вимагають ChatService і AccessService. Операції: findByLoginIdentity, createUser, setLanguage, deleteUserCascade
IStorage - надає Database, вимагає Data Access
ITextGeneration - надає TextGenerationService, вимагає ChatService. Операції: screenMessage, generateReply(persona, mood, language, messages, memories), runDecision
IIdentity - надає Identity Provider, вимагає AccessService. Операція: verifyToken

## Межі та правила
UC1 деталізується повністю. UC2–UC5 окремих компонентів не мають, вони показані лише як додаткові операції IChatApi, бо для них немає вимог, сценаріїв і процесів у попередніх завданнях
Web interface і ChatService залежать одне від одного через два інтерфейси: команди користувача (IChatApi) і події для користувача (IClientEvents)
Зовнішні системи викликаються лише двома компонентами: TextGenerationService - ChatService, Identity Provider - AccessService
Дані між користувачем і системою передаються по HTTPS (TLS 1.2 і вище)
Сутності моделі даних доступні тільки через Data Access. Сутності, показані учасниками діаграм Завдання 3, у цій моделі представляють шар даних (Data Access і AgentStateService)
Логіка створення спогадів і оновлення настрою описується лише як операції AgentStateService, її внутрішній зміст поза обсягом

## Критерії приймання
Кожен компонент і залежність трасується до моделі даних, вимог, взаємодії або процесу з попередніх завдань
Межа системи чітка, зовнішні інтеграції лежать поза нею
Кожен інтерфейс має одного надавача й щонайменше одного споживача
Назви операцій інтерфейсів відповідають викликам із діаграм послідовностей і процесу
Усі сутності моделі даних із Завдання 1 доступні через Data Access
Діаграма відрендерена з component.puml