# Nordic Storage Exclusion

Every change to a nordic storage exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic storage exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 10 |
| cargo class | code | 4 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Finance team.
