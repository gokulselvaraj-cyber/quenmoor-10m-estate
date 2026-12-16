# Gulf1Reinsurance Deductible

Underwriting authority limits apply to the gulf1reinsurance deductible; amounts above the limit go to a referral queue.
Every change to a gulf1reinsurance deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| priority | int | 3 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Finance team.
