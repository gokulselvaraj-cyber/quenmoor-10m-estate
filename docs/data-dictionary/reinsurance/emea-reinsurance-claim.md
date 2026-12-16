# Emea Reinsurance Claim

The emea reinsurance claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea reinsurance claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
