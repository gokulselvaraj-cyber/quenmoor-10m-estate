# Nordic1Inland Instalment

The nightly batch picks up open nordic1inland instalment records and carries them into the bordereau extract.
Finance reconciles the nordic1inland instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
