# Emea Fleet Reconciliation

Finance reconciles the emea fleet reconciliation totals against the ledger at the end of each period.
The emea fleet reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 16 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Operations team.
