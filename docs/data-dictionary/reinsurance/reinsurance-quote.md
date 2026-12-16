# Reinsurance Quote

Finance reconciles the reinsurance quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the reinsurance quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| container count | int | 5 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| currency code | code | 3 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Operations team.
