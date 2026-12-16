# Project Document

The project document is created when the broker binds cover and is closed once the final settlement is posted.
The project document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| remarks | str | 120 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| quantity | int | 9 |

Owner: Finance team.
