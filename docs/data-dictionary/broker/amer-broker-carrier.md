# Amer Broker Carrier

The amer broker carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer broker carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Finance team.
