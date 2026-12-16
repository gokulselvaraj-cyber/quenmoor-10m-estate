# Iberia Transit Route

The iberia transit route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia transit route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| created by | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
