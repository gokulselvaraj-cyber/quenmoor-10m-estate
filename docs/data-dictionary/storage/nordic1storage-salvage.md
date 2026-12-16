# Nordic1Storage Salvage

The nordic1storage salvage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1storage salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 10 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Reinsurance team.
