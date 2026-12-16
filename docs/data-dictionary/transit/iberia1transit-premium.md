# Iberia1Transit Premium

The iberia1transit premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1transit premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| line count | int | 5 |
| priority | int | 3 |
| container count | int | 5 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Underwriting team.
