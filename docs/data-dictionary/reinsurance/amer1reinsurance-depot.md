# Amer1Reinsurance Depot

Finance reconciles the amer1reinsurance depot totals against the ledger at the end of each period.
The amer1reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| container count | int | 5 |
| currency code | code | 3 |
| cargo class | code | 4 |
| remarks | str | 120 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Finance team.
