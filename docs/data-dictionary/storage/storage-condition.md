# Storage Condition

Every change to a storage condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the storage condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 10 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Underwriting team.
