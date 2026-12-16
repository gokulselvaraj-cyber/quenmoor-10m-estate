# Nordic Cargo Cancellation

The nordic cargo cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nordic cargo cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| expiry date | date | 8 |
| container count | int | 5 |
| broker ref | str | 14 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Claims team.
