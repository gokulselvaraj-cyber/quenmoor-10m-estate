# Nordic Cargo Premium

Finance reconciles the nordic cargo premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic cargo premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 16 |
| treaty ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Operations team.
