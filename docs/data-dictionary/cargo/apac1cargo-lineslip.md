# Apac1Cargo Lineslip

Underwriting authority limits apply to the apac1cargo lineslip; amounts above the limit go to a referral queue.
Every change to a apac1cargo lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| gross amount | dec | 15 |

Owner: Claims team.
