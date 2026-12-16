# Nordic1Hull Statement

Underwriting authority limits apply to the nordic1hull statement; amounts above the limit go to a referral queue.
Every change to a nordic1hull statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| created by | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Finance team.
