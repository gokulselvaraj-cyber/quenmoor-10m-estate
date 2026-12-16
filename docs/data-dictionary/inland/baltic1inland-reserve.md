# Baltic1Inland Reserve

The baltic1inland reserve is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1inland reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
