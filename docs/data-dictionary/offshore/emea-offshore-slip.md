# Emea Offshore Slip

The nightly batch picks up open emea offshore slip records and carries them into the bordereau extract.
The emea offshore slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| country code | code | 2 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| container count | int | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| priority | int | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
