# Nordic1Hull Lineslip

The nordic1hull lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1hull lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| line count | int | 5 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| contact email | str | 80 |
| container count | int | 5 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
