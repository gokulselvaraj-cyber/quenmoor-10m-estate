# Baltic1Reinsurance Exclusion

Finance reconciles the baltic1reinsurance exclusion totals against the ledger at the end of each period.
The baltic1reinsurance exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| remarks | str | 120 |

Owner: Finance team.
