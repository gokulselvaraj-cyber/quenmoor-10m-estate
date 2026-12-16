# Apac1Cargo Renewal

Underwriting authority limits apply to the apac1cargo renewal; amounts above the limit go to a referral queue.
Every change to a apac1cargo renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| line count | int | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Operations team.
