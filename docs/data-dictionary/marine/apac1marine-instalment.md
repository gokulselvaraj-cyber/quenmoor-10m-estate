# Apac1Marine Instalment

Finance reconciles the apac1marine instalment totals against the ledger at the end of each period.
The apac1marine instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
