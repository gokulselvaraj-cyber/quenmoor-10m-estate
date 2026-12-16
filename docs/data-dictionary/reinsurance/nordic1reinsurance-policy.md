# Nordic1Reinsurance Policy

Finance reconciles the nordic1reinsurance policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1reinsurance policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Underwriting team.
