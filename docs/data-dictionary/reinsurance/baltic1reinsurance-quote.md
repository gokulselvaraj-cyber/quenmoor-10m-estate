# Baltic1Reinsurance Quote

Finance reconciles the baltic1reinsurance quote totals against the ledger at the end of each period.
The nightly batch picks up open baltic1reinsurance quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| line count | int | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Underwriting team.
