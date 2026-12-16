# Baltic Broker Quote

The baltic broker quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic broker quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| container count | int | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Finance team.
