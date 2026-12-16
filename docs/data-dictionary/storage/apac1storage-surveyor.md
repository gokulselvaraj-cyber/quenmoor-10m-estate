# Apac1Storage Surveyor

Finance reconciles the apac1storage surveyor totals against the ledger at the end of each period.
The apac1storage surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |

Owner: Finance team.
