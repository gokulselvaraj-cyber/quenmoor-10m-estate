# Iberia1Project Binder

The iberia1project binder is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1project binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 10 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Finance team.
