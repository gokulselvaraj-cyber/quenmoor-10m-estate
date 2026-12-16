# Nordic1Liability Recovery

Every change to a nordic1liability recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1liability recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| remarks | str | 120 |
| status code | code | 3 |
| line count | int | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Finance team.
