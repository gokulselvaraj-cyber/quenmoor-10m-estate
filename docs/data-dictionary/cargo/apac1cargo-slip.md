# Apac1Cargo Slip

The nightly batch picks up open apac1cargo slip records and carries them into the bordereau extract.
The apac1cargo slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 10 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Claims team.
