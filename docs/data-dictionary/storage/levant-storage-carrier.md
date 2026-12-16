# Levant Storage Carrier

The levant storage carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant storage carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Finance team.
