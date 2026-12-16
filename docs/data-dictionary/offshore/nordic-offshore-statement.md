# Nordic Offshore Statement

Every change to a nordic offshore statement is written to the audit table with the user id and a timestamp.
The nordic offshore statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 12 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| created by | str | 12 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Operations team.
