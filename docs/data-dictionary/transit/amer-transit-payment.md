# Amer Transit Payment

Every change to a amer transit payment is written to the audit table with the user id and a timestamp.
Every change to a amer transit payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| effective date | date | 8 |

Owner: Operations team.
