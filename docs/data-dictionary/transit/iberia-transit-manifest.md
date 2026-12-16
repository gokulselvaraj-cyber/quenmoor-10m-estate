# Iberia Transit Manifest

The iberia transit manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia transit manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| container count | int | 5 |
| cargo class | code | 4 |
| effective date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| expiry date | date | 8 |
| status code | code | 3 |
| broker ref | str | 14 |

Owner: Reinsurance team.
