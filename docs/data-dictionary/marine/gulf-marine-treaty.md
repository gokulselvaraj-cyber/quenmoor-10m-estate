# Gulf Marine Treaty

Every change to a gulf marine treaty is written to the audit table with the user id and a timestamp.
The gulf marine treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| port of discharge | str | 5 |
| container count | int | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Operations team.
