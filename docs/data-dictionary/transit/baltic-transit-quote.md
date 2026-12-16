# Baltic Transit Quote

Every change to a baltic transit quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic transit quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| insured name | str | 60 |
| currency code | code | 3 |
| priority | int | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.
