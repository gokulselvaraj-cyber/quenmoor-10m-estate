# Emea1Fleet Route

The emea1fleet route is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1fleet route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 10 |
| priority | int | 3 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of loading | str | 5 |
| voyage ref | str | 16 |

Owner: Claims team.
