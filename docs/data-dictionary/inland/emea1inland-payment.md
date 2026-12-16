# Emea1Inland Payment

The emea1inland payment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1inland payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
