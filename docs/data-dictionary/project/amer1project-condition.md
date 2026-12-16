# Amer1Project Condition

Underwriting authority limits apply to the amer1project condition; amounts above the limit go to a referral queue.
The amer1project condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
