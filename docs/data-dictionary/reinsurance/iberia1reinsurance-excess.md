# Iberia1Reinsurance Excess

Finance reconciles the iberia1reinsurance excess totals against the ledger at the end of each period.
The nightly batch picks up open iberia1reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| vessel name | str | 40 |
| line count | int | 5 |
| treaty ref | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Claims team.
