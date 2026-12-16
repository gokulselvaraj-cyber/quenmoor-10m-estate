# Emea Marine Cancellation

The nightly batch picks up open emea marine cancellation records and carries them into the bordereau extract.
The emea marine cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Finance team.
