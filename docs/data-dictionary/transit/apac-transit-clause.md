# Apac Transit Clause

Every change to a apac transit clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac transit clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 12 |
| line count | int | 5 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| cargo class | code | 4 |

Owner: Claims team.
