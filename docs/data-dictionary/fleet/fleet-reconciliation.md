# Fleet Reconciliation

Finance reconciles the fleet reconciliation totals against the ledger at the end of each period.
The fleet reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| insured name | str | 60 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| currency code | code | 3 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Finance team.
