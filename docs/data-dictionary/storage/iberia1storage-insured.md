# Iberia1Storage Insured

The iberia1storage insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1storage insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| cargo class | code | 4 |
| contact email | str | 80 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Finance team.
