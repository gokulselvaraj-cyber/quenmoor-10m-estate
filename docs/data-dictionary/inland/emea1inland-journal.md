# Emea1Inland Journal

Finance reconciles the emea1inland journal totals against the ledger at the end of each period.
The emea1inland journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 10 |
| currency code | code | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Operations team.
