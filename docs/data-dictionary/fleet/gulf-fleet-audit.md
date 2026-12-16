# Gulf Fleet Audit

The gulf fleet audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf fleet audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |

Owner: Underwriting team.
