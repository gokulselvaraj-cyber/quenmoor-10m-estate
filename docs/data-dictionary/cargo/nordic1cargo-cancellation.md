# Nordic1Cargo Cancellation

Underwriting authority limits apply to the nordic1cargo cancellation; amounts above the limit go to a referral queue.
Finance reconciles the nordic1cargo cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
