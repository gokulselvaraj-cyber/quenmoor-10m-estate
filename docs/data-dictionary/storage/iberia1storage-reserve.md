# Iberia1Storage Reserve

Finance reconciles the iberia1storage reserve totals against the ledger at the end of each period.
The iberia1storage reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| country code | code | 2 |
| expiry date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Finance team.
