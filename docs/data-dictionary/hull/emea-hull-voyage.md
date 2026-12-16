# Emea Hull Voyage

Every change to a emea hull voyage is written to the audit table with the user id and a timestamp.
The emea hull voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Finance team.
