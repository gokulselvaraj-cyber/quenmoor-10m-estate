# Storage Depot

The storage depot is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the storage depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Reinsurance team.
