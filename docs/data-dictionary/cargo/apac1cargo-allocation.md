# Apac1Cargo Allocation

The nightly batch picks up open apac1cargo allocation records and carries them into the bordereau extract.
Finance reconciles the apac1cargo allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Finance team.
