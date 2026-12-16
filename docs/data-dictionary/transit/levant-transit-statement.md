# Levant Transit Statement

Every change to a levant transit statement is written to the audit table with the user id and a timestamp.
Finance reconciles the levant transit statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 10 |
| peril code | code | 4 |
| vessel name | str | 40 |
| line count | int | 5 |
| priority | int | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Finance team.
