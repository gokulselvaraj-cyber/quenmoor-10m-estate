# Nordic Storage Deductible

Finance reconciles the nordic storage deductible totals against the ledger at the end of each period.
The nightly batch picks up open nordic storage deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| country code | code | 2 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Reinsurance team.
