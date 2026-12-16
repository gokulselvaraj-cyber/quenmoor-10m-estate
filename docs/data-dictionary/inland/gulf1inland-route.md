# Gulf1Inland Route

The gulf1inland route is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1inland route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 16 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| country code | code | 2 |
| settlement date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Claims team.
