# Levant Transit Deductible

Every change to a levant transit deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant transit deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| created by | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Claims team.
