# Emea Storage Settlement

The nightly batch picks up open emea storage settlement records and carries them into the bordereau extract.
The emea storage settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Operations team.
