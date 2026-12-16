# Storage Reserve

Every change to a storage reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the storage reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| quantity | int | 9 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Operations team.
