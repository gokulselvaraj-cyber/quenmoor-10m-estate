# Iberia1Broker Clause

Every change to a iberia1broker clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1broker clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| contact email | str | 80 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Operations team.
