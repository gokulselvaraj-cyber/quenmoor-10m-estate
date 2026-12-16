# Nordic1Hull Incident

Every change to a nordic1hull incident is written to the audit table with the user id and a timestamp.
Every change to a nordic1hull incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Finance team.
