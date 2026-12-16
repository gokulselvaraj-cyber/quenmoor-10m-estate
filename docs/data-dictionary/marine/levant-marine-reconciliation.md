# Levant Marine Reconciliation

The levant marine reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| created by | str | 12 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Claims team.
