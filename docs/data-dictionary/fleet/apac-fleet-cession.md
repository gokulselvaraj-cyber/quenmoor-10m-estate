# Apac Fleet Cession

The apac fleet cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac fleet cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 10 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Operations team.
