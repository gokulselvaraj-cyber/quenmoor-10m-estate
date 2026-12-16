# Iberia Hull Ledger

The iberia hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia hull ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| rate pct | dec | 7 |

Owner: Operations team.
