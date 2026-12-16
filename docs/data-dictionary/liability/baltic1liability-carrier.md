# Baltic1Liability Carrier

The baltic1liability carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1liability carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| effective date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Finance team.
