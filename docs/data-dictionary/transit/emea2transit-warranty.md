# Emea2Transit Warranty

The emea2transit warranty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2transit warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Finance team.
