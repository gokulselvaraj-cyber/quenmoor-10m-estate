# Iberia1Reinsurance Exposure

The nightly batch picks up open iberia1reinsurance exposure records and carries them into the bordereau extract.
The nightly batch picks up open iberia1reinsurance exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| container count | int | 5 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Finance team.
