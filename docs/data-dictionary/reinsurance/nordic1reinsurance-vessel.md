# Nordic1Reinsurance Vessel

Finance reconciles the nordic1reinsurance vessel totals against the ledger at the end of each period.
The nightly batch picks up open nordic1reinsurance vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| created ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Underwriting team.
