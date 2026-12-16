# Nordic1Fleet Statement

The nordic1fleet statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1fleet statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| contact email | str | 80 |
| remarks | str | 120 |
| cargo class | code | 4 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.
