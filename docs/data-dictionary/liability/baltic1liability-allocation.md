# Baltic1Liability Allocation

The nightly batch picks up open baltic1liability allocation records and carries them into the bordereau extract.
Finance reconciles the baltic1liability allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 16 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
