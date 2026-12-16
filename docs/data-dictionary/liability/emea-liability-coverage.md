# Emea Liability Coverage

The emea liability coverage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea liability coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |

Owner: Claims team.
