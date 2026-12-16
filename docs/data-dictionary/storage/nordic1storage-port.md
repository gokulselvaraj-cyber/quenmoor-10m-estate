# Nordic1Storage Port

Finance reconciles the nordic1storage port totals against the ledger at the end of each period.
Every change to a nordic1storage port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Operations team.
