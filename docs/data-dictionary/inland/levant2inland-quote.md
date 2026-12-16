# Levant2Inland Quote

Underwriting authority limits apply to the levant2inland quote; amounts above the limit go to a referral queue.
Every change to a levant2inland quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Claims team.
