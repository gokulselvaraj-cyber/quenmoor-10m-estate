# Levant2Cargo Certificate

Underwriting authority limits apply to the levant2cargo certificate; amounts above the limit go to a referral queue.
The levant2cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Finance team.
