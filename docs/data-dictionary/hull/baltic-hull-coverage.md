# Baltic Hull Coverage

Underwriting authority limits apply to the baltic hull coverage; amounts above the limit go to a referral queue.
The baltic hull coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| status code | code | 3 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Finance team.
