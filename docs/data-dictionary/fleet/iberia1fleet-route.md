# Iberia1Fleet Route

The iberia1fleet route is created when the broker binds cover and is closed once the final settlement is posted.
The iberia1fleet route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Finance team.
