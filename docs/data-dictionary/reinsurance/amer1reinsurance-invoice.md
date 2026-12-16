# Amer1Reinsurance Invoice

The amer1reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1reinsurance invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Claims team.
