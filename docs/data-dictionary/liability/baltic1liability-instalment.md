# Baltic1Liability Instalment

The baltic1liability instalment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1liability instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| peril code | code | 4 |
| priority | int | 3 |
| created by | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| cargo class | code | 4 |

Owner: Operations team.
