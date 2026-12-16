# Iberia1Fleet Reconciliation

Underwriting authority limits apply to the iberia1fleet reconciliation; amounts above the limit go to a referral queue.
Every change to a iberia1fleet reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 12 |
| currency code | code | 3 |
| created by | str | 12 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.
