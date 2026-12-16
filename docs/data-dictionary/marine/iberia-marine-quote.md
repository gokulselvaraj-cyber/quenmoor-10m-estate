# Iberia Marine Quote

Underwriting authority limits apply to the iberia marine quote; amounts above the limit go to a referral queue.
The iberia marine quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| currency code | code | 3 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Underwriting team.
