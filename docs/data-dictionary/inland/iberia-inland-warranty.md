# Iberia Inland Warranty

The nightly batch picks up open iberia inland warranty records and carries them into the bordereau extract.
Finance reconciles the iberia inland warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| quantity | int | 9 |
| effective date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Finance team.
