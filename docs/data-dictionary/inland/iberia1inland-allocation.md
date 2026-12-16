# Iberia1Inland Allocation

The nightly batch picks up open iberia1inland allocation records and carries them into the bordereau extract.
The iberia1inland allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 12 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Claims team.
