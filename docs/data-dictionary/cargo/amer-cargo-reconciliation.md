# Amer Cargo Reconciliation

Every change to a amer cargo reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer cargo reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |

Owner: Underwriting team.
