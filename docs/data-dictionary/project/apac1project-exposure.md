# Apac1Project Exposure

The apac1project exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1project exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
