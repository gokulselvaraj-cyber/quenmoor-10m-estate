# Nordic Reinsurance Condition

Finance reconciles the nordic reinsurance condition totals against the ledger at the end of each period.
The nightly batch picks up open nordic reinsurance condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 16 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| contact email | str | 80 |
| quantity | int | 9 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| container count | int | 5 |

Owner: Underwriting team.
