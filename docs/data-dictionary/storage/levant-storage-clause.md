# Levant Storage Clause

Finance reconciles the levant storage clause totals against the ledger at the end of each period.
Every change to a levant storage clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
