# Levant Liability Instalment

The nightly batch picks up open levant liability instalment records and carries them into the bordereau extract.
Finance reconciles the levant liability instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| status code | code | 3 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| broker ref | str | 14 |
| voyage ref | str | 16 |

Owner: Finance team.
