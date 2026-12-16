# Iberia Project Cancellation

The iberia project cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia project cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| line count | int | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
