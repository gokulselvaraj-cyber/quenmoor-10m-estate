# Emea2Cargo Allocation

Underwriting authority limits apply to the emea2cargo allocation; amounts above the limit go to a referral queue.
Finance reconciles the emea2cargo allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Operations team.
