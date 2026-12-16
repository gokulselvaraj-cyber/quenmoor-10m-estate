# Amer1Reinsurance Insured

Finance reconciles the amer1reinsurance insured totals against the ledger at the end of each period.
The amer1reinsurance insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| country code | code | 2 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Operations team.
