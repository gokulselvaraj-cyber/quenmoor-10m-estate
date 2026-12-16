# Baltic1Cargo Limit

Finance reconciles the baltic1cargo limit totals against the ledger at the end of each period.
Every change to a baltic1cargo limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 16 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Finance team.
