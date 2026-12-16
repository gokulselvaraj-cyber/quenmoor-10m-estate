# Levant Storage Claim

Finance reconciles the levant storage claim totals against the ledger at the end of each period.
The levant storage claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| priority | int | 3 |
| vessel name | str | 40 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Claims team.
