# Gulf Storage Premium

Finance reconciles the gulf storage premium totals against the ledger at the end of each period.
The gulf storage premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| currency code | code | 3 |

Owner: Underwriting team.
