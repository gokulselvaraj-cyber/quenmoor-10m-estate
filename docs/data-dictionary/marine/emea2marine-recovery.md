# Emea2Marine Recovery

Every change to a emea2marine recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2marine recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| insured name | str | 60 |
| line count | int | 5 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Reinsurance team.
