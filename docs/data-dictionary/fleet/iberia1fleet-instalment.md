# Iberia1Fleet Instalment

Finance reconciles the iberia1fleet instalment totals against the ledger at the end of each period.
The nightly batch picks up open iberia1fleet instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Finance team.
