# Baltic Hull Premium

Finance reconciles the baltic hull premium totals against the ledger at the end of each period.
The baltic hull premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |

Owner: Reinsurance team.
