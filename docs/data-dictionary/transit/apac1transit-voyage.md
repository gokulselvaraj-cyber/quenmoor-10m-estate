# Apac1Transit Voyage

Every change to a apac1transit voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1transit voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 10 |
| cargo class | code | 4 |
| peril code | code | 4 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Finance team.
