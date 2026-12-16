# Iberia1Inland Certificate

The iberia1inland certificate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1inland certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 10 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| peril code | code | 4 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
