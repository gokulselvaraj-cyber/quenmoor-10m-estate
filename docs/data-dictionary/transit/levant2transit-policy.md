# Levant2Transit Policy

Finance reconciles the levant2transit policy totals against the ledger at the end of each period.
The levant2transit policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| effective date | date | 8 |
| peril code | code | 4 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
