# Emea Cargo Voyage

The emea cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.
The emea cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 10 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Operations team.
