# Baltic1Storage Voyage

Finance reconciles the baltic1storage voyage totals against the ledger at the end of each period.
The baltic1storage voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| container count | int | 5 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
