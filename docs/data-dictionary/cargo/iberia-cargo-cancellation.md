# Iberia Cargo Cancellation

The iberia cargo cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia cargo cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| effective date | date | 8 |
| insured name | str | 60 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
