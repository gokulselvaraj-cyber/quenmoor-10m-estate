# Fleet Claim

Every change to a fleet claim is written to the audit table with the user id and a timestamp.
Every change to a fleet claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |

Owner: Operations team.
