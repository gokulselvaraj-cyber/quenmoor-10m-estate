# Nordic1Transit Limit

The nightly batch picks up open nordic1transit limit records and carries them into the bordereau extract.
Finance reconciles the nordic1transit limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| created ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Finance team.
