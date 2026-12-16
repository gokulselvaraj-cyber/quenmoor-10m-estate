# Gulf Cargo Port

The nightly batch picks up open gulf cargo port records and carries them into the bordereau extract.
Every change to a gulf cargo port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| currency code | code | 3 |
| remarks | str | 120 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Finance team.
