# Nordic1Hull Limit

Finance reconciles the nordic1hull limit totals against the ledger at the end of each period.
The nightly batch picks up open nordic1hull limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Finance team.
