# Baltic1Transit Excess

The nightly batch picks up open baltic1transit excess records and carries them into the bordereau extract.
Finance reconciles the baltic1transit excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Finance team.
