# Nordic1Fleet Instalment

The nightly batch picks up open nordic1fleet instalment records and carries them into the bordereau extract.
Finance reconciles the nordic1fleet instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| insured name | str | 60 |
| status code | code | 3 |
| currency code | code | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
