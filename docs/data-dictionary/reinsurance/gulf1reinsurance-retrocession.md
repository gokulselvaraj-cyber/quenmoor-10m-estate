# Gulf1Reinsurance Retrocession

Underwriting authority limits apply to the gulf1reinsurance retrocession; amounts above the limit go to a referral queue.
The gulf1reinsurance retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| status code | code | 3 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.
