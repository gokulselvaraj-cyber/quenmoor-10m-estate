# Levant Project Exposure

Underwriting authority limits apply to the levant project exposure; amounts above the limit go to a referral queue.
Finance reconciles the levant project exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| line count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Finance team.
