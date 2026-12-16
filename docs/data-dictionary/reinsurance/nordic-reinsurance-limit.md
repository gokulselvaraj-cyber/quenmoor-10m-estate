# Nordic Reinsurance Limit

The nightly batch picks up open nordic reinsurance limit records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic reinsurance limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| country code | code | 2 |
| created ts | ts | 26 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Underwriting team.
