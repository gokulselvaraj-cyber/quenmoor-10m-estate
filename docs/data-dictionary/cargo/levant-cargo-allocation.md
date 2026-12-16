# Levant Cargo Allocation

Underwriting authority limits apply to the levant cargo allocation; amounts above the limit go to a referral queue.
Finance reconciles the levant cargo allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Finance team.
