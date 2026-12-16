# Apac Transit Settlement

The apac transit settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac transit settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| created ts | ts | 26 |
| status code | code | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
