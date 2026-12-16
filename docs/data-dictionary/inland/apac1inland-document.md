# Apac1Inland Document

The apac1inland document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1inland document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| contact email | str | 80 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
