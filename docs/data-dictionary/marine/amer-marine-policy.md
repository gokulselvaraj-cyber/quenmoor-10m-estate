# Amer Marine Policy

Every change to a amer marine policy is written to the audit table with the user id and a timestamp.
The amer marine policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 16 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| contact email | str | 80 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Operations team.
