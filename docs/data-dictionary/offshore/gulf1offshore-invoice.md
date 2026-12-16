# Gulf1Offshore Invoice

The gulf1offshore invoice is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1offshore invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 12 |
| created by | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| priority | int | 3 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Finance team.
