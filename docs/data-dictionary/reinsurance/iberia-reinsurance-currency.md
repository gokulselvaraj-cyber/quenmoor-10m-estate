# Iberia Reinsurance Currency

Underwriting authority limits apply to the iberia reinsurance currency; amounts above the limit go to a referral queue.
The iberia reinsurance currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Underwriting team.
