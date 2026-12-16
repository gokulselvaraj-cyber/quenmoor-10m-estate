# Baltic1Storage Reconciliation

The baltic1storage reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1storage reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| quantity | int | 9 |
| insured name | str | 60 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Claims team.
