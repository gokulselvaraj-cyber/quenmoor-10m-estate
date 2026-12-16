# Nordic Reinsurance Rate

Underwriting authority limits apply to the nordic reinsurance rate; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic reinsurance rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Reinsurance team.
