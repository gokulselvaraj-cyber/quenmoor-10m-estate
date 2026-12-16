# Iberia Cargo Recovery

Underwriting authority limits apply to the iberia cargo recovery; amounts above the limit go to a referral queue.
Every change to a iberia cargo recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |
| status code | code | 3 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Claims team.
