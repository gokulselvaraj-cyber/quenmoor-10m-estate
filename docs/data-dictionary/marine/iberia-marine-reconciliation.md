# Iberia Marine Reconciliation

Every change to a iberia marine reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia marine reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| line count | int | 5 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Finance team.
