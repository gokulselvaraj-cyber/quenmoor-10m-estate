# Nordic1Project Settlement

Finance reconciles the nordic1project settlement totals against the ledger at the end of each period.
The nordic1project settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| status code | code | 3 |
| net amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Finance team.
