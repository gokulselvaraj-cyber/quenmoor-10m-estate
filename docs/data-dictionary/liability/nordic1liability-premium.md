# Nordic1Liability Premium

Finance reconciles the nordic1liability premium totals against the ledger at the end of each period.
Every change to a nordic1liability premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| updated ts | ts | 26 |

Owner: Finance team.
