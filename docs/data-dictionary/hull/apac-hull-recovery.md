# Apac Hull Recovery

The apac hull recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac hull recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| priority | int | 3 |
| expiry date | date | 8 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Reinsurance team.
