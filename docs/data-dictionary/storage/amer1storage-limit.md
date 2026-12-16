# Amer1Storage Limit

Finance reconciles the amer1storage limit totals against the ledger at the end of each period.
The amer1storage limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Operations team.
