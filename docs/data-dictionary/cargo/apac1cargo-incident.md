# Apac1Cargo Incident

The apac1cargo incident is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1cargo incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| insured name | str | 60 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Finance team.
