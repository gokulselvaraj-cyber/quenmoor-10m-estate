# Apac Cargo Peril

The apac cargo peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac cargo peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| priority | int | 3 |
| treaty ref | str | 12 |
| created by | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| contact email | str | 80 |

Owner: Operations team.
