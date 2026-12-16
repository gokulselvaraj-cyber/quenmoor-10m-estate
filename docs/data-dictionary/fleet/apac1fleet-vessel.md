# Apac1Fleet Vessel

The apac1fleet vessel is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1fleet vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| status code | code | 3 |
| priority | int | 3 |

Owner: Underwriting team.
