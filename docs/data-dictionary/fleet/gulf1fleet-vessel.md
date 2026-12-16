# Gulf1Fleet Vessel

The gulf1fleet vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1fleet vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
