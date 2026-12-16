# Iberia1Cargo Coverage

Every change to a iberia1cargo coverage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1cargo coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| insured name | str | 60 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
