# Gulf Hull Peril

The gulf hull peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf hull peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| remarks | str | 120 |
| effective date | date | 8 |
| currency code | code | 3 |
| cargo class | code | 4 |
| quantity | int | 9 |
| container count | int | 5 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Reinsurance team.
