# Apac1Reinsurance Bordereau

The apac1reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1reinsurance bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| country code | code | 2 |
| vessel name | str | 40 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
