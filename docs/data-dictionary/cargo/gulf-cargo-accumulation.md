# Gulf Cargo Accumulation

The gulf cargo accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| settlement date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Finance team.
