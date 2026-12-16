# Levant2Broker Tariff

The nightly batch picks up open levant2broker tariff records and carries them into the bordereau extract.
The levant2broker tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Claims team.
