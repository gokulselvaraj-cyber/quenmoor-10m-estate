# Baltic1Offshore Certificate

The baltic1offshore certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1offshore certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| currency code | code | 3 |

Owner: Claims team.
