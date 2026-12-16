# Levant2Project Peril

Finance reconciles the levant2project peril totals against the ledger at the end of each period.
The levant2project peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| insured name | str | 60 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| country code | code | 2 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| created by | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |

Owner: Claims team.
