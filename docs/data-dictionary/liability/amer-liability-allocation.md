# Amer Liability Allocation

Every change to a amer liability allocation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer liability allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| broker ref | str | 14 |
| settlement date | date | 8 |

Owner: Reinsurance team.
