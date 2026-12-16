# Nordic1Cargo Route

Finance reconciles the nordic1cargo route totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1cargo route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| status code | code | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Operations team.
