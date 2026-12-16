# Emea Cargo Certificate

The emea cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea cargo certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Claims team.
