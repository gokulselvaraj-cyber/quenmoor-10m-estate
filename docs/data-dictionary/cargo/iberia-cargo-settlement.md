# Iberia Cargo Settlement

The iberia cargo settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia cargo settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
