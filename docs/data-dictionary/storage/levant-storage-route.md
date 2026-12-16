# Levant Storage Route

Every change to a levant storage route is written to the audit table with the user id and a timestamp.
The levant storage route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| container count | int | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Finance team.
