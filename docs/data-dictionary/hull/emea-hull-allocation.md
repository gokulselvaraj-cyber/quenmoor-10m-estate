# Emea Hull Allocation

The nightly batch picks up open emea hull allocation records and carries them into the bordereau extract.
Finance reconciles the emea hull allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| insured name | str | 60 |

Owner: Finance team.
