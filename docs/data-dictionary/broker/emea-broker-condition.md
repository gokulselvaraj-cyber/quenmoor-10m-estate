# Emea Broker Condition

The emea broker condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea broker condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| net amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
