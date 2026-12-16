# Nordic Cargo Incident

Every change to a nordic cargo incident is written to the audit table with the user id and a timestamp.
The nordic cargo incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 10 |
| country code | code | 2 |
| effective date | date | 8 |
| remarks | str | 120 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |

Owner: Finance team.
