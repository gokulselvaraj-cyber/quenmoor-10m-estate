# Amer1Storage Carrier

Underwriting authority limits apply to the amer1storage carrier; amounts above the limit go to a referral queue.
The amer1storage carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| country code | code | 2 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Underwriting team.
