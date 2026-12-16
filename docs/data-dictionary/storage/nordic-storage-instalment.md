# Nordic Storage Instalment

Underwriting authority limits apply to the nordic storage instalment; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic storage instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Reinsurance team.
