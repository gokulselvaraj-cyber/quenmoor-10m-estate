# Levant2Broker Certificate

Finance reconciles the levant2broker certificate totals against the ledger at the end of each period.
The levant2broker certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| priority | int | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Claims team.
