# Nordic1Cargo Reserve

Finance reconciles the nordic1cargo reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1cargo reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| broker ref | str | 14 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.
