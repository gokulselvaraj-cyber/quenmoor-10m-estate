# Gulf Fleet Accumulation

Finance reconciles the gulf fleet accumulation totals against the ledger at the end of each period.
The gulf fleet accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| treaty ref | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Reinsurance team.
