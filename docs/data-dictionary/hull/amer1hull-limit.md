# Amer1Hull Limit

The amer1hull limit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1hull limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Reinsurance team.
