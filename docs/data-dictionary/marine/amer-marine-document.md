# Amer Marine Document

Every change to a amer marine document is written to the audit table with the user id and a timestamp.
The amer marine document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| created ts | ts | 26 |

Owner: Claims team.
