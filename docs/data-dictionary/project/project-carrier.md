# Project Carrier

Underwriting authority limits apply to the project carrier; amounts above the limit go to a referral queue.
The project carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Operations team.
