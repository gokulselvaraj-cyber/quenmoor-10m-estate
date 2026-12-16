# Emea Storage Commission

Every change to a emea storage commission is written to the audit table with the user id and a timestamp.
The emea storage commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| line count | int | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| rate pct | dec | 7 |

Owner: Finance team.
