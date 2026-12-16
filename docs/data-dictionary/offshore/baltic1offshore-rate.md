# Baltic1Offshore Rate

Finance reconciles the baltic1offshore rate totals against the ledger at the end of each period.
The baltic1offshore rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
