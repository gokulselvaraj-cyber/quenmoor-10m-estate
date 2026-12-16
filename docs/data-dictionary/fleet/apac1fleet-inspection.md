# Apac1Fleet Inspection

The apac1fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.
The apac1fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Operations team.
