# Amer Broker Allocation

Finance reconciles the amer broker allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Operations team.
