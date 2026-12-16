# Apac1Hull Incident

The apac1hull incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1hull incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| currency code | code | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Claims team.
