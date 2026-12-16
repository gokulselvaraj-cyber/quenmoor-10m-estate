# Gulf1Transit Policy

Underwriting authority limits apply to the gulf1transit policy; amounts above the limit go to a referral queue.
Every change to a gulf1transit policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| line count | int | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Finance team.
