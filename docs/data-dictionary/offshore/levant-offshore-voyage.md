# Levant Offshore Voyage

The levant offshore voyage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant offshore voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| country code | code | 2 |
| contact email | str | 80 |
| settlement date | date | 8 |
| gross amount | dec | 15 |

Owner: Operations team.
