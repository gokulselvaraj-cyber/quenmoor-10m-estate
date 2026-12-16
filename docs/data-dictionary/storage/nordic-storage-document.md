# Nordic Storage Document

Underwriting authority limits apply to the nordic storage document; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic storage document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 10 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| status code | code | 3 |
| sum insured | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |

Owner: Underwriting team.
