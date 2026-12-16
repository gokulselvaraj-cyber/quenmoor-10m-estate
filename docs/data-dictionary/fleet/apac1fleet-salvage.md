# Apac1Fleet Salvage

Finance reconciles the apac1fleet salvage totals against the ledger at the end of each period.
The apac1fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
