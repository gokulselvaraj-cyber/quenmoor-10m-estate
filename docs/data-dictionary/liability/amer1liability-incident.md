# Amer1Liability Incident

The amer1liability incident is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1liability incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 16 |
| container count | int | 5 |
| line count | int | 5 |
| status code | code | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| peril code | code | 4 |

Owner: Operations team.
