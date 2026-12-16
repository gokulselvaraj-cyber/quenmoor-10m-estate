# Amer Liability Condition

The amer liability condition is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer liability condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| broker ref | str | 14 |
| effective date | date | 8 |

Owner: Reinsurance team.
