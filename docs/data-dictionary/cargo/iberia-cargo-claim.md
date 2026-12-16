# Iberia Cargo Claim

Finance reconciles the iberia cargo claim totals against the ledger at the end of each period.
The iberia cargo claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| status code | code | 3 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Reinsurance team.
