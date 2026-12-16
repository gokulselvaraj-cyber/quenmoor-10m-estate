# Emea Cargo Rate

The emea cargo rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea cargo rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Finance team.
