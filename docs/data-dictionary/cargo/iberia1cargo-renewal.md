# Iberia1Cargo Renewal

The nightly batch picks up open iberia1cargo renewal records and carries them into the bordereau extract.
Finance reconciles the iberia1cargo renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| status code | code | 3 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| priority | int | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
