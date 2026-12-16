# Emea Marine Surveyor

Every change to a emea marine surveyor is written to the audit table with the user id and a timestamp.
The emea marine surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Operations team.
