# Apac Transit Shipment

The apac transit shipment is created when the broker binds cover and is closed once the final settlement is posted.
The apac transit shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| transit ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| created by | str | 12 |

Owner: Operations team.
