# Apac Inland Reserve

Finance reconciles the apac inland reserve totals against the ledger at the end of each period.
The nightly batch picks up open apac inland reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 10 |
| effective date | date | 8 |
| currency code | code | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| line count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Finance team.
