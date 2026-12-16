# Baltic1Offshore Excess

Finance reconciles the baltic1offshore excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1offshore excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| country code | code | 2 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |

Owner: Operations team.
