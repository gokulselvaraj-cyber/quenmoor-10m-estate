# Iberia Hull Carrier

Finance reconciles the iberia hull carrier totals against the ledger at the end of each period.
Every change to a iberia hull carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| currency code | code | 3 |
| created by | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Finance team.
