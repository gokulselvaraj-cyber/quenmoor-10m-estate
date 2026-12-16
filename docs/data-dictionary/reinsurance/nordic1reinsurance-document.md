# Nordic1Reinsurance Document

The nightly batch picks up open nordic1reinsurance document records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1reinsurance document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
