# Gulf Storage Limit

The gulf storage limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf storage limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 16 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Finance team.
