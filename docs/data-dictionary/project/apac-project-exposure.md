# Apac Project Exposure

The nightly batch picks up open apac project exposure records and carries them into the bordereau extract.
The apac project exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| currency code | code | 3 |
| effective date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Reinsurance team.
