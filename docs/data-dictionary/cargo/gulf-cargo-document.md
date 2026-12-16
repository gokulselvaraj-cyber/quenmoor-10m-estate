# Gulf Cargo Document

Every change to a gulf cargo document is written to the audit table with the user id and a timestamp.
Every change to a gulf cargo document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 10 |
| currency code | code | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
