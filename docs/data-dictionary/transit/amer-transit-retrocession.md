# Amer Transit Retrocession

Underwriting authority limits apply to the amer transit retrocession; amounts above the limit go to a referral queue.
The amer transit retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 12 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| line count | int | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Operations team.
