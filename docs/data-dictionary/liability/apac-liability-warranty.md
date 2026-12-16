# Apac Liability Warranty

Every change to a apac liability warranty is written to the audit table with the user id and a timestamp.
The apac liability warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| insured name | str | 60 |
| line count | int | 5 |
| status code | code | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |

Owner: Finance team.
