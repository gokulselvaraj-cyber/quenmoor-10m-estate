# Iberia Fleet Retrocession

The iberia fleet retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia fleet retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Reinsurance team.
