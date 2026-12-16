# Emea Hull Recovery

Finance reconciles the emea hull recovery totals against the ledger at the end of each period.
The emea hull recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| net amount | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Operations team.
