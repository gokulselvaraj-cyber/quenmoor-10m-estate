# Amer Fleet Container

Finance reconciles the amer fleet container totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer fleet container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 10 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Finance team.
