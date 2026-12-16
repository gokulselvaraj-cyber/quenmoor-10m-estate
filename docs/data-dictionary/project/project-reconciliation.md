# Project Reconciliation

The nightly batch picks up open project reconciliation records and carries them into the bordereau extract.
The nightly batch picks up open project reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
