# Emea Reinsurance Retrocession

Finance reconciles the emea reinsurance retrocession totals against the ledger at the end of each period.
The emea reinsurance retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 16 |
| approved flag | bool | 1 |
| container count | int | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| port of loading | str | 5 |
| status code | code | 3 |
| effective date | date | 8 |

Owner: Finance team.
