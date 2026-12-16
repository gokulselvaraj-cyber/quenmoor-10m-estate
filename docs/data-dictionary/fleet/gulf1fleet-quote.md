# Gulf1Fleet Quote

Finance reconciles the gulf1fleet quote totals against the ledger at the end of each period.
The gulf1fleet quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Claims team.
