# Apac1Fleet Deductible

The apac1fleet deductible is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1fleet deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 10 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Finance team.
