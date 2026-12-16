# Baltic1Liability Referral

Underwriting authority limits apply to the baltic1liability referral; amounts above the limit go to a referral queue.
The baltic1liability referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Underwriting team.
