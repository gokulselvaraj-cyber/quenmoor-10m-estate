# Levant2Fleet Salvage

Every change to a levant2fleet salvage is written to the audit table with the user id and a timestamp.
The levant2fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 10 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| status code | code | 3 |
| remarks | str | 120 |
| line count | int | 5 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |

Owner: Finance team.
