# Gulf Inland Policy

Finance reconciles the gulf inland policy totals against the ledger at the end of each period.
The gulf inland policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 10 |
| container count | int | 5 |
| country code | code | 2 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
