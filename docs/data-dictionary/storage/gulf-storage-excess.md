# Gulf Storage Excess

Every change to a gulf storage excess is written to the audit table with the user id and a timestamp.
The gulf storage excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| remarks | str | 120 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Finance team.
