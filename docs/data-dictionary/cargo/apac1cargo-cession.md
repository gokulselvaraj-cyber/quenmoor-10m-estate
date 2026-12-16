# Apac1Cargo Cession

The apac1cargo cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1cargo cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Finance team.
