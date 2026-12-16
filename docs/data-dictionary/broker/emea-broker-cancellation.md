# Emea Broker Cancellation

The emea broker cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea broker cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| remarks | str | 120 |
| line count | int | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
