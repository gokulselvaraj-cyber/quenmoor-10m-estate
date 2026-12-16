# Nordic Hull Voyage

Every change to a nordic hull voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic hull voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| container count | int | 5 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| net amount | dec | 15 |

Owner: Finance team.
