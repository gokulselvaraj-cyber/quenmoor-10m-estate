# Emea Transit Rate

The emea transit rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea transit rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Claims team.
