# Nordic Fleet Route

Every change to a nordic fleet route is written to the audit table with the user id and a timestamp.
The nordic fleet route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Finance team.
