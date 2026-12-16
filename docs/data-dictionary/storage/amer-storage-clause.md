# Amer Storage Clause

The amer storage clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer storage clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 10 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| line count | int | 5 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| vessel name | str | 40 |
| container count | int | 5 |
| currency code | code | 3 |
| broker ref | str | 14 |
| approved flag | bool | 1 |

Owner: Claims team.
