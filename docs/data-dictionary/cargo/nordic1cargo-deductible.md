# Nordic1Cargo Deductible

Underwriting authority limits apply to the nordic1cargo deductible; amounts above the limit go to a referral queue.
Finance reconciles the nordic1cargo deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Claims team.
