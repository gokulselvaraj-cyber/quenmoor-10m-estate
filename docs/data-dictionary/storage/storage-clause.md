# Storage Clause

Every change to a storage clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the storage clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Claims team.
