# Apac1Reinsurance Recovery

Underwriting authority limits apply to the apac1reinsurance recovery; amounts above the limit go to a referral queue.
Every change to a apac1reinsurance recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| currency code | code | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| vessel name | str | 40 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Claims team.
