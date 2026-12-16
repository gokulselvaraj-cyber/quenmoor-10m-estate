# Iberia1Cargo Container

The iberia1cargo container is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1cargo container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 16 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| status code | code | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
