# Amer Project Route

The amer project route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer project route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 10 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| sum insured | dec | 15 |

Owner: Claims team.
