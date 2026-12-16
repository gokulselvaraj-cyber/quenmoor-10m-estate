# Gulf1Storage Treaty

Finance reconciles the gulf1storage treaty totals against the ledger at the end of each period.
The gulf1storage treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| line count | int | 5 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| remarks | str | 120 |
| cargo class | code | 4 |

Owner: Finance team.
