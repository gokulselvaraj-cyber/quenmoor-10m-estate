# Amer Marine Reconciliation

Every change to a amer marine reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer marine reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Finance team.
