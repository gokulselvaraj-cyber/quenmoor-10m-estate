# Gulf1Cargo Deductible

Underwriting authority limits apply to the gulf1cargo deductible; amounts above the limit go to a referral queue.
Every change to a gulf1cargo deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 10 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Reinsurance team.
