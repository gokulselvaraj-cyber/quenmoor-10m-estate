# Nordic Reinsurance Voyage

Finance reconciles the nordic reinsurance voyage totals against the ledger at the end of each period.
The nightly batch picks up open nordic reinsurance voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Claims team.
