# Apac Inland Document

The nightly batch picks up open apac inland document records and carries them into the bordereau extract.
Finance reconciles the apac inland document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| priority | int | 3 |
| peril code | code | 4 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
