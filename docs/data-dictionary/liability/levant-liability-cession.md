# Levant Liability Cession

The levant liability cession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant liability cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 16 |
| vessel name | str | 40 |
| insured name | str | 60 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| status code | code | 3 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Reinsurance team.
