# Gulf Reinsurance Payment

The nightly batch picks up open gulf reinsurance payment records and carries them into the bordereau extract.
Finance reconciles the gulf reinsurance payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Claims team.
