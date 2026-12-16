# Iberia1Inland Tariff

The nightly batch picks up open iberia1inland tariff records and carries them into the bordereau extract.
The iberia1inland tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
