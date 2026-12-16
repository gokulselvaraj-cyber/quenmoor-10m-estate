# Iberia1Hull Container

The iberia1hull container is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1hull container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 16 |
| cargo class | code | 4 |
| container count | int | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| line count | int | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Operations team.
