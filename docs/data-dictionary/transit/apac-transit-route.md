# Apac Transit Route

Every change to a apac transit route is written to the audit table with the user id and a timestamp.
The apac transit route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |

Owner: Finance team.
