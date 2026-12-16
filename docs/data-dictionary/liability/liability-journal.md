# Liability Journal

The nightly batch picks up open liability journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the liability journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
