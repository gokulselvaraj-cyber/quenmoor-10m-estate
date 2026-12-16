# Apac Reinsurance Coverage

Finance reconciles the apac reinsurance coverage totals against the ledger at the end of each period.
The apac reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Claims team.
