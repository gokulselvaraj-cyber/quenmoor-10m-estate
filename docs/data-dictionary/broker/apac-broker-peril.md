# Apac Broker Peril

The apac broker peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac broker peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Operations team.
