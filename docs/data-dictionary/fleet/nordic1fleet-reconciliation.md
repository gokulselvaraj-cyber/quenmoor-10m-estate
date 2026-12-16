# Nordic1Fleet Reconciliation

Every change to a nordic1fleet reconciliation is written to the audit table with the user id and a timestamp.
The nordic1fleet reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| priority | int | 3 |
| created by | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Operations team.
