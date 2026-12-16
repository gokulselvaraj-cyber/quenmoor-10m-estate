# Iberia1Offshore Policy

Underwriting authority limits apply to the iberia1offshore policy; amounts above the limit go to a referral queue.
The iberia1offshore policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| country code | code | 2 |
| priority | int | 3 |
| effective date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
