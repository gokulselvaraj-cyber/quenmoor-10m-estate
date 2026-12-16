# Amer Storage Port

The amer storage port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer storage port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Underwriting team.
