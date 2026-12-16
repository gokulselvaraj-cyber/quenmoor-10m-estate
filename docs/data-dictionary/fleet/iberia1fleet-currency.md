# Iberia1Fleet Currency

Underwriting authority limits apply to the iberia1fleet currency; amounts above the limit go to a referral queue.
The iberia1fleet currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Finance team.
