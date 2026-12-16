# Apac Hull Warranty

The apac hull warranty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac hull warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| remarks | str | 120 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
