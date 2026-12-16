# Iberia Project Manifest

Underwriting authority limits apply to the iberia project manifest; amounts above the limit go to a referral queue.
The iberia project manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 10 |
| priority | int | 3 |
| expiry date | date | 8 |
| line count | int | 5 |
| created ts | ts | 26 |
| container count | int | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| effective date | date | 8 |
| currency code | code | 3 |
| quantity | int | 9 |

Owner: Finance team.
