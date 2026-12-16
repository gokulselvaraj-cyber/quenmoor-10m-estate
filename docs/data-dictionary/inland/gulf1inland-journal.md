# Gulf1Inland Journal

Every change to a gulf1inland journal is written to the audit table with the user id and a timestamp.
The gulf1inland journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| cargo class | code | 4 |
| priority | int | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| container count | int | 5 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |

Owner: Underwriting team.
