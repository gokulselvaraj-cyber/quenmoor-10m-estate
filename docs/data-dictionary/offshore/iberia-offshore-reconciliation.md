# Iberia Offshore Reconciliation

Every change to a iberia offshore reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia offshore reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| port of loading | str | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Claims team.
