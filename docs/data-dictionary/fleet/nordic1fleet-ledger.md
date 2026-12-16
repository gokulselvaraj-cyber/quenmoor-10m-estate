# Nordic1Fleet Ledger

The nordic1fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1fleet ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| quantity | int | 9 |
| priority | int | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
