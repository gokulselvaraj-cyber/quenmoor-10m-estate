# Gulf Hull Reconciliation

Finance reconciles the gulf hull reconciliation totals against the ledger at the end of each period.
Every change to a gulf hull reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |
| created by | str | 12 |
| line count | int | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Finance team.
