# Iberia Broker Claim

The iberia broker claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia broker claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| contact email | str | 80 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Operations team.
