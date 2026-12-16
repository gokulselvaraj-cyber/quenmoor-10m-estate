# Apac Marine Recovery

Underwriting authority limits apply to the apac marine recovery; amounts above the limit go to a referral queue.
Every change to a apac marine recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
