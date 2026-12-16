# Gulf Cargo Voyage

Every change to a gulf cargo voyage is written to the audit table with the user id and a timestamp.
The gulf cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| line count | int | 5 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Operations team.
