# Emea Inland Warranty

The emea inland warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea inland warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| status code | code | 3 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Operations team.
