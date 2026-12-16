# Gulf Storage Document

Every change to a gulf storage document is written to the audit table with the user id and a timestamp.
The gulf storage document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| country code | code | 2 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
