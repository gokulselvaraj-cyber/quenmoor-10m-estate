# Amer1Liability Settlement

Underwriting authority limits apply to the amer1liability settlement; amounts above the limit go to a referral queue.
The amer1liability settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 10 |
| peril code | code | 4 |
| expiry date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| country code | code | 2 |
| quantity | int | 9 |
| tax amount | dec | 13 |

Owner: Operations team.
