# Nordic Fleet Condition

Finance reconciles the nordic fleet condition totals against the ledger at the end of each period.
Every change to a nordic fleet condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 10 |
| created ts | ts | 26 |
| created by | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
