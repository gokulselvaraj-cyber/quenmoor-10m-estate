# Baltic1Fleet Reconciliation

Finance reconciles the baltic1fleet reconciliation totals against the ledger at the end of each period.
Every change to a baltic1fleet reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| vessel name | str | 40 |
| port of discharge | str | 5 |

Owner: Underwriting team.
