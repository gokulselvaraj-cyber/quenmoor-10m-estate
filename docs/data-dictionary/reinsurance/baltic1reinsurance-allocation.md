# Baltic1Reinsurance Allocation

Finance reconciles the baltic1reinsurance allocation totals against the ledger at the end of each period.
The nightly batch picks up open baltic1reinsurance allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 12 |
| container count | int | 5 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| quantity | int | 9 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
