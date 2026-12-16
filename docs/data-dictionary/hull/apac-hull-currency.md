# Apac Hull Currency

Every change to a apac hull currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac hull currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 16 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| quantity | int | 9 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Finance team.
