# Iberia Broker Allocation

The iberia broker allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia broker allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Finance team.
