# Emea Broker Salvage

The emea broker salvage is created when the broker binds cover and is closed once the final settlement is posted.
The emea broker salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
