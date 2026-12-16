# Nordic1Offshore Deductible

Finance reconciles the nordic1offshore deductible totals against the ledger at the end of each period.
The nordic1offshore deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
