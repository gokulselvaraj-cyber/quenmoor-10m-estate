# Levant2Inland Carrier

Underwriting authority limits apply to the levant2inland carrier; amounts above the limit go to a referral queue.
Every change to a levant2inland carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| priority | int | 3 |
| tax amount | dec | 13 |
| currency code | code | 3 |

Owner: Finance team.
