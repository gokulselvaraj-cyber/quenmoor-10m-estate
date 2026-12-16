# Nordic1Inland Recovery

Every change to a nordic1inland recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1inland recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| vessel name | str | 40 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Finance team.
