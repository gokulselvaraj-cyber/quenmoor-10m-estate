# Iberia1Cargo Excess

Finance reconciles the iberia1cargo excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1cargo excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| cargo class | code | 4 |
| container count | int | 5 |
| country code | code | 2 |
| net amount | dec | 15 |

Owner: Operations team.
