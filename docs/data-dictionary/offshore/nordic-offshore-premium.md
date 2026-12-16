# Nordic Offshore Premium

The nordic offshore premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic offshore premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Finance team.
