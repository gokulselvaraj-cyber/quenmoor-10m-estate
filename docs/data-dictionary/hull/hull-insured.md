# Hull Insured

The hull insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the hull insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| container count | int | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Operations team.
