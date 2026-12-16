# Emea1Fleet Container

Finance reconciles the emea1fleet container totals against the ledger at the end of each period.
The emea1fleet container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Claims team.
