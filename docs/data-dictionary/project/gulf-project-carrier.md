# Gulf Project Carrier

The nightly batch picks up open gulf project carrier records and carries them into the bordereau extract.
The gulf project carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| effective date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
