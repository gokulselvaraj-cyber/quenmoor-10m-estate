# Nordic Liability Deductible

Finance reconciles the nordic liability deductible totals against the ledger at the end of each period.
The nightly batch picks up open nordic liability deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 10 |
| container count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Underwriting team.
