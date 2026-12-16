# Amer1Reinsurance Deductible

The nightly batch picks up open amer1reinsurance deductible records and carries them into the bordereau extract.
Finance reconciles the amer1reinsurance deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |

Owner: Underwriting team.
