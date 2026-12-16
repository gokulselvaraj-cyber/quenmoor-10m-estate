# Gulf Storage Reconciliation

Underwriting authority limits apply to the gulf storage reconciliation; amounts above the limit go to a referral queue.
Every change to a gulf storage reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Finance team.
