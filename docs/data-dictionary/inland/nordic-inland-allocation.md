# Nordic Inland Allocation

Finance reconciles the nordic inland allocation totals against the ledger at the end of each period.
The nightly batch picks up open nordic inland allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |
| expiry date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
