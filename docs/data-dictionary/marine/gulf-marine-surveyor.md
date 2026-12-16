# Gulf Marine Surveyor

The gulf marine surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf marine surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| created by | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |

Owner: Finance team.
