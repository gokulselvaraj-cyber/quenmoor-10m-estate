# Iberia1Broker Reconciliation

Underwriting authority limits apply to the iberia1broker reconciliation; amounts above the limit go to a referral queue.
Every change to a iberia1broker reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| created by | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
