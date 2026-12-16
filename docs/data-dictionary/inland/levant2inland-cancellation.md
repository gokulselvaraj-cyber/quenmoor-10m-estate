# Levant2Inland Cancellation

The levant2inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2inland cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Operations team.
