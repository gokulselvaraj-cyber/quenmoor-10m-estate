# Nordic Broker Voyage

The nightly batch picks up open nordic broker voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic broker voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| priority | int | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Underwriting team.
