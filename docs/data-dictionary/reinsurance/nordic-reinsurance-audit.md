# Nordic Reinsurance Audit

The nightly batch picks up open nordic reinsurance audit records and carries them into the bordereau extract.
The nightly batch picks up open nordic reinsurance audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
