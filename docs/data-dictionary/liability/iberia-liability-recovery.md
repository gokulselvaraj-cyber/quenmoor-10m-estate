# Iberia Liability Recovery

The iberia liability recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia liability recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Reinsurance team.
