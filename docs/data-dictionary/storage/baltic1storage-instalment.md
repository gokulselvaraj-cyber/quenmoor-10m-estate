# Baltic1Storage Instalment

Finance reconciles the baltic1storage instalment totals against the ledger at the end of each period.
The baltic1storage instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| priority | int | 3 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |

Owner: Finance team.
