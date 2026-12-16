# Nordic1Broker Statement

Every change to a nordic1broker statement is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1broker statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Finance team.
