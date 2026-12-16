# Nordic1Reinsurance Recovery

The nightly batch picks up open nordic1reinsurance recovery records and carries them into the bordereau extract.
The nightly batch picks up open nordic1reinsurance recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Reinsurance team.
