# Apac1Hull Excess

Underwriting authority limits apply to the apac1hull excess; amounts above the limit go to a referral queue.
Every change to a apac1hull excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Finance team.
