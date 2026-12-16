# Apac Liability Coverage

Every change to a apac liability coverage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac liability coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| currency code | code | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Operations team.
