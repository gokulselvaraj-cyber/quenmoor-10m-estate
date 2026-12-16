# Nordic1Marine Premium

Every change to a nordic1marine premium is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1marine premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Finance team.
