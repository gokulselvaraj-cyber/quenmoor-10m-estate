# Nordic Fleet Ledger

The nordic fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic fleet ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |
| status code | code | 3 |
| insured name | str | 60 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
