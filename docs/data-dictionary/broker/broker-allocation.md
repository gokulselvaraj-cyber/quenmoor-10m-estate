# Broker Allocation

Underwriting authority limits apply to the broker allocation; amounts above the limit go to a referral queue.
Finance reconciles the broker allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| container count | int | 5 |

Owner: Finance team.
