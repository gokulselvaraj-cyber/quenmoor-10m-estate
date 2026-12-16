# Emea1Transit Vessel

The emea1transit vessel is created when the broker binds cover and is closed once the final settlement is posted.
The emea1transit vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| status code | code | 3 |

Owner: Operations team.
