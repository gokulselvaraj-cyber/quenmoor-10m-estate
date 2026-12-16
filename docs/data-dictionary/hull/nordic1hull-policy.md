# Nordic1Hull Policy

Every change to a nordic1hull policy is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1hull policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Finance team.
