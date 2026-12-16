# Gulf Fleet Currency

Finance reconciles the gulf fleet currency totals against the ledger at the end of each period.
The gulf fleet currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Finance team.
