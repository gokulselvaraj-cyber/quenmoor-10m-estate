# Hull Invoice

The hull invoice is created when the broker binds cover and is closed once the final settlement is posted.
The hull invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
