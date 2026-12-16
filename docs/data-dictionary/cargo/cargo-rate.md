# Cargo Rate

Finance reconciles the cargo rate totals against the ledger at the end of each period.
Every change to a cargo rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 16 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| country code | code | 2 |
| gross amount | dec | 15 |
| net amount | dec | 15 |

Owner: Finance team.
