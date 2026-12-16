# Amer Fleet Instalment

Finance reconciles the amer fleet instalment totals against the ledger at the end of each period.
The amer fleet instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| peril code | code | 4 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |

Owner: Finance team.
