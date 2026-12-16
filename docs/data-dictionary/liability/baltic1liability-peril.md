# Baltic1Liability Peril

The baltic1liability peril is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1liability peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 16 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Operations team.
