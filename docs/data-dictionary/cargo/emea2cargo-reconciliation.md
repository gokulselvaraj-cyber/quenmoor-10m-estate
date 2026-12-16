# Emea2Cargo Reconciliation

Underwriting authority limits apply to the emea2cargo reconciliation; amounts above the limit go to a referral queue.
Every change to a emea2cargo reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Finance team.
