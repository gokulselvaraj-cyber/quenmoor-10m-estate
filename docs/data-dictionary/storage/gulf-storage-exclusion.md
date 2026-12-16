# Gulf Storage Exclusion

The gulf storage exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf storage exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Finance team.
