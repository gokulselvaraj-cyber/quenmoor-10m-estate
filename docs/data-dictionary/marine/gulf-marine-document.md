# Gulf Marine Document

Every change to a gulf marine document is written to the audit table with the user id and a timestamp.
The gulf marine document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 16 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Finance team.
