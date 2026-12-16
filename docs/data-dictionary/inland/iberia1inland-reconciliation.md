# Iberia1Inland Reconciliation

Every change to a iberia1inland reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1inland reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
