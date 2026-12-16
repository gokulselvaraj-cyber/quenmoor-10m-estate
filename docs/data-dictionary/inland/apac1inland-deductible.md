# Apac1Inland Deductible

Every change to a apac1inland deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1inland deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |

Owner: Underwriting team.
