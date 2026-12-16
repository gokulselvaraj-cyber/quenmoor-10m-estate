# Apac Storage Depot

The nightly batch picks up open apac storage depot records and carries them into the bordereau extract.
Finance reconciles the apac storage depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| priority | int | 3 |
| status code | code | 3 |
| contact email | str | 80 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Finance team.
