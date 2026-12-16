# Baltic1Cargo Exposure

Finance reconciles the baltic1cargo exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1cargo exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Operations team.
