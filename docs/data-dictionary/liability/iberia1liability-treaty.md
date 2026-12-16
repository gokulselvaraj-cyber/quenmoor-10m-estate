# Iberia1Liability Treaty

The iberia1liability treaty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1liability treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Claims team.
