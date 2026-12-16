# Levant2Fleet Peril

Finance reconciles the levant2fleet peril totals against the ledger at the end of each period.
The levant2fleet peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Operations team.
