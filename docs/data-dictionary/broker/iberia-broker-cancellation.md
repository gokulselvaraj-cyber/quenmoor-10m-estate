# Iberia Broker Cancellation

The nightly batch picks up open iberia broker cancellation records and carries them into the bordereau extract.
The iberia broker cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| quantity | int | 9 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
