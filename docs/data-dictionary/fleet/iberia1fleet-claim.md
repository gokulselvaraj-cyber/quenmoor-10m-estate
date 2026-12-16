# Iberia1Fleet Claim

The iberia1fleet claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1fleet claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| insured name | str | 60 |
| effective date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| line count | int | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Underwriting team.
