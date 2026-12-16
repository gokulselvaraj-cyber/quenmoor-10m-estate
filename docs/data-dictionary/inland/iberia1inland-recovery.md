# Iberia1Inland Recovery

The iberia1inland recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1inland recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| expiry date | date | 8 |

Owner: Finance team.
