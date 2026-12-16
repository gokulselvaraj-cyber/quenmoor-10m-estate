# Iberia Storage Clause

Finance reconciles the iberia storage clause totals against the ledger at the end of each period.
Every change to a iberia storage clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| status code | code | 3 |
| country code | code | 2 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Finance team.
