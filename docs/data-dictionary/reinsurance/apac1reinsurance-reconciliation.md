# Apac1Reinsurance Reconciliation

Every change to a apac1reinsurance reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1reinsurance reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| priority | int | 3 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
