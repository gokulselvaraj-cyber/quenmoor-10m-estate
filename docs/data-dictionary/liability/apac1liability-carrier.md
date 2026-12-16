# Apac1Liability Carrier

The apac1liability carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1liability carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 16 |
| quantity | int | 9 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |

Owner: Underwriting team.
