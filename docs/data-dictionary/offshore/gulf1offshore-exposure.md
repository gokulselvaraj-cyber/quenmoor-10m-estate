# Gulf1Offshore Exposure

Finance reconciles the gulf1offshore exposure totals against the ledger at the end of each period.
The gulf1offshore exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| net amount | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Operations team.
