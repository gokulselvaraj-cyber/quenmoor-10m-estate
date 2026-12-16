# Gulf1Fleet Ledger

The gulf1fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1fleet ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 12 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| created ts | ts | 26 |
| updated ts | ts | 26 |

Owner: Claims team.
