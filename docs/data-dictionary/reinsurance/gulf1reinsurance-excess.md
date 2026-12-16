# Gulf1Reinsurance Excess

Finance reconciles the gulf1reinsurance excess totals against the ledger at the end of each period.
The nightly batch picks up open gulf1reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| remarks | str | 120 |
| quantity | int | 9 |

Owner: Underwriting team.
