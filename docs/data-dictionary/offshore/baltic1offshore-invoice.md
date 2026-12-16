# Baltic1Offshore Invoice

The baltic1offshore invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1offshore invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| priority | int | 3 |
| gross amount | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Claims team.
