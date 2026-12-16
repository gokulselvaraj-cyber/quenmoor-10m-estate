# Gulf1Hull Insured

The gulf1hull insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1hull insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| net amount | dec | 15 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| line count | int | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Operations team.
