# Gulf1Inland Reserve

Every change to a gulf1inland reserve is written to the audit table with the user id and a timestamp.
The gulf1inland reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 10 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Reinsurance team.
