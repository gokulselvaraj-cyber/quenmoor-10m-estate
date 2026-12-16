# Iberia Hull Payment

Finance reconciles the iberia hull payment totals against the ledger at the end of each period.
The iberia hull payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 10 |
| insured name | str | 60 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
