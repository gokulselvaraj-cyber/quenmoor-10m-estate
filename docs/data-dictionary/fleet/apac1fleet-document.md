# Apac1Fleet Document

The apac1fleet document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1fleet document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Finance team.
