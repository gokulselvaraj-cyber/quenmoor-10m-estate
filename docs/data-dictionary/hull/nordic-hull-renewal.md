# Nordic Hull Renewal

Every change to a nordic hull renewal is written to the audit table with the user id and a timestamp.
The nordic hull renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Claims team.
