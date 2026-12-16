# Gulf1Cargo Container

Finance reconciles the gulf1cargo container totals against the ledger at the end of each period.
The gulf1cargo container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| created ts | ts | 26 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Claims team.
