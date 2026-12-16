# Iberia Liability Deductible

Underwriting authority limits apply to the iberia liability deductible; amounts above the limit go to a referral queue.
The iberia liability deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| status code | code | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Claims team.
