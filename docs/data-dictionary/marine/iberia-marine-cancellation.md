# Iberia Marine Cancellation

The nightly batch picks up open iberia marine cancellation records and carries them into the bordereau extract.
The iberia marine cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
