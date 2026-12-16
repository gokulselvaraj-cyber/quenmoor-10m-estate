# Apac1Fleet Route

Underwriting authority limits apply to the apac1fleet route; amounts above the limit go to a referral queue.
Finance reconciles the apac1fleet route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
