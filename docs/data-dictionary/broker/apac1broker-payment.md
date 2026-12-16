# Apac1Broker Payment

Every change to a apac1broker payment is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1broker payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
