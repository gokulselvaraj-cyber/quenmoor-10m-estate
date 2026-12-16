# Levant2Cargo Statement

The levant2cargo statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2cargo statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
