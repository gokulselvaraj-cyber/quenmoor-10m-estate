# Iberia Hull Recovery

Underwriting authority limits apply to the iberia hull recovery; amounts above the limit go to a referral queue.
The iberia hull recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| remarks | str | 120 |
| currency code | code | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Reinsurance team.
