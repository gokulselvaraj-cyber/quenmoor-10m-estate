# Emea2Cargo Document

The nightly batch picks up open emea2cargo document records and carries them into the bordereau extract.
The emea2cargo document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Claims team.
