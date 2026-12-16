# Emea Broker Endorsement

The emea broker endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea broker endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| container count | int | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| insured name | str | 60 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Reinsurance team.
