# Baltic1Storage Binder

Finance reconciles the baltic1storage binder totals against the ledger at the end of each period.
The baltic1storage binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |

Owner: Underwriting team.
