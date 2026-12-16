# Emea Reinsurance Accumulation

The emea reinsurance accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea reinsurance accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| created ts | ts | 26 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Finance team.
