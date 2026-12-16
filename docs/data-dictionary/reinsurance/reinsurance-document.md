# Reinsurance Document

Underwriting authority limits apply to the reinsurance document; amounts above the limit go to a referral queue.
Finance reconciles the reinsurance document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| peril code | code | 4 |
| expiry date | date | 8 |

Owner: Finance team.
