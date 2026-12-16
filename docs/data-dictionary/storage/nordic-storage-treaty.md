# Nordic Storage Treaty

Every change to a nordic storage treaty is written to the audit table with the user id and a timestamp.
The nordic storage treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| priority | int | 3 |
| created by | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Claims team.
