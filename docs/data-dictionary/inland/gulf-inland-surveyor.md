# Gulf Inland Surveyor

Every change to a gulf inland surveyor is written to the audit table with the user id and a timestamp.
The gulf inland surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
