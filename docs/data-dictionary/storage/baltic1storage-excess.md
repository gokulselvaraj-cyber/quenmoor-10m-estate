# Baltic1Storage Excess

The nightly batch picks up open baltic1storage excess records and carries them into the bordereau extract.
The baltic1storage excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 12 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| created by | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| currency code | code | 3 |
| line count | int | 5 |
| settlement date | date | 8 |
| country code | code | 2 |
| treaty ref | str | 12 |
| vessel name | str | 40 |

Owner: Claims team.
