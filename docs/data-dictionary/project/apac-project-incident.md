# Apac Project Incident

Every change to a apac project incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac project incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 16 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Finance team.
