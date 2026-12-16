# Levant2Inland Policy

Underwriting authority limits apply to the levant2inland policy; amounts above the limit go to a referral queue.
Every change to a levant2inland policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Finance team.
