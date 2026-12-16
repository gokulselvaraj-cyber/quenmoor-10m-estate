# Emea2Hull Carrier

The emea2hull carrier is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2hull carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Operations team.
