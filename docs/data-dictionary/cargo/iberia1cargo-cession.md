# Iberia1Cargo Cession

The iberia1cargo cession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1cargo cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Operations team.
