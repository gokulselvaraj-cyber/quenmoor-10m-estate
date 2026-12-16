# Emea Hull Coverage

Every change to a emea hull coverage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea hull coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| settlement date | date | 8 |
| container count | int | 5 |
| cargo class | code | 4 |
| created by | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Claims team.
