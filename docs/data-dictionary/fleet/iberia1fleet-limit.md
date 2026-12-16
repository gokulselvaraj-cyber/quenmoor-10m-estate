# Iberia1Fleet Limit

The nightly batch picks up open iberia1fleet limit records and carries them into the bordereau extract.
Finance reconciles the iberia1fleet limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Finance team.
