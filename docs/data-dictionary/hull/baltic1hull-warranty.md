# Baltic1Hull Warranty

Underwriting authority limits apply to the baltic1hull warranty; amounts above the limit go to a referral queue.
Every change to a baltic1hull warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Finance team.
