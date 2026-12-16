# Apac1Transit Allocation

Underwriting authority limits apply to the apac1transit allocation; amounts above the limit go to a referral queue.
The apac1transit allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| container count | int | 5 |
| line count | int | 5 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| broker ref | str | 14 |

Owner: Underwriting team.
