# Apac1Reinsurance Allocation

Finance reconciles the apac1reinsurance allocation totals against the ledger at the end of each period.
The nightly batch picks up open apac1reinsurance allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 16 |
| priority | int | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Claims team.
