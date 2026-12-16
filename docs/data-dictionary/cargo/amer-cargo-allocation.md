# Amer Cargo Allocation

Finance reconciles the amer cargo allocation totals against the ledger at the end of each period.
The nightly batch picks up open amer cargo allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| quantity | int | 9 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
