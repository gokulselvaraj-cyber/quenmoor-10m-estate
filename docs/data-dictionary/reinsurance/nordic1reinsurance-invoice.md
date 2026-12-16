# Nordic1Reinsurance Invoice

The nightly batch picks up open nordic1reinsurance invoice records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1reinsurance invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
