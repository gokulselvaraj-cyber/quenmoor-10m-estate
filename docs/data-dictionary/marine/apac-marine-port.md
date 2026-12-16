# Apac Marine Port

Finance reconciles the apac marine port totals against the ledger at the end of each period.
The apac marine port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| contact email | str | 80 |
| currency code | code | 3 |
| effective date | date | 8 |
| peril code | code | 4 |

Owner: Reinsurance team.
