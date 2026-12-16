# Amer1Fleet Exposure

Finance reconciles the amer1fleet exposure totals against the ledger at the end of each period.
Every change to a amer1fleet exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| remarks | str | 120 |

Owner: Operations team.
