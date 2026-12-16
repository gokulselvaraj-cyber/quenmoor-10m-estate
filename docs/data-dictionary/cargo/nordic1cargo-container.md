# Nordic1Cargo Container

Underwriting authority limits apply to the nordic1cargo container; amounts above the limit go to a referral queue.
Finance reconciles the nordic1cargo container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Reinsurance team.
