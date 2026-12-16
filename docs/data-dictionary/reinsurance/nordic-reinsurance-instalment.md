# Nordic Reinsurance Instalment

The nightly batch picks up open nordic reinsurance instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic reinsurance instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
