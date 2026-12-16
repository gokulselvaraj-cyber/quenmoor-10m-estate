# Apac1Hull Reconciliation

The nightly batch picks up open apac1hull reconciliation records and carries them into the bordereau extract.
The apac1hull reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 10 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Claims team.
