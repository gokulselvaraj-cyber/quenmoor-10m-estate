# Amer Fleet Statement

Underwriting authority limits apply to the amer fleet statement; amounts above the limit go to a referral queue.
Every change to a amer fleet statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
