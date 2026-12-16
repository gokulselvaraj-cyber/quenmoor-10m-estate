# Emea1Reinsurance Allocation

The nightly batch picks up open emea1reinsurance allocation records and carries them into the bordereau extract.
Finance reconciles the emea1reinsurance allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 16 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Operations team.
