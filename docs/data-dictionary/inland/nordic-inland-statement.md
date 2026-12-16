# Nordic Inland Statement

Finance reconciles the nordic inland statement totals against the ledger at the end of each period.
The nordic inland statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 16 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |

Owner: Claims team.
