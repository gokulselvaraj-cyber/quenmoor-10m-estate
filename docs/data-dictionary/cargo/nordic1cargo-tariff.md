# Nordic1Cargo Tariff

Finance reconciles the nordic1cargo tariff totals against the ledger at the end of each period.
The nordic1cargo tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| net amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| port of loading | str | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.
