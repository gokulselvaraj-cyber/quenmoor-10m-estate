# Levant Project Invoice

Finance reconciles the levant project invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant project invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| settlement date | date | 8 |

Owner: Operations team.
