# Nordic1Marine Policy

The nordic1marine policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1marine policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| currency code | code | 3 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
