# Emea2Project Allocation

The nightly batch picks up open emea2project allocation records and carries them into the bordereau extract.
Finance reconciles the emea2project allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 10 |
| container count | int | 5 |
| settlement date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Underwriting team.
