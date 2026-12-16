# Iberia Reinsurance Quote

Finance reconciles the iberia reinsurance quote totals against the ledger at the end of each period.
The nightly batch picks up open iberia reinsurance quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 16 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Underwriting team.
