# Levant Liability Voyage

Finance reconciles the levant liability voyage totals against the ledger at the end of each period.
The levant liability voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| container count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| priority | int | 3 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Operations team.
