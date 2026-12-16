# Iberia1Storage Clause

Every change to a iberia1storage clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1storage clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| currency code | code | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Operations team.
