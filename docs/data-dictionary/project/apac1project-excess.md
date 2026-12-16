# Apac1Project Excess

The nightly batch picks up open apac1project excess records and carries them into the bordereau extract.
The apac1project excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Claims team.
