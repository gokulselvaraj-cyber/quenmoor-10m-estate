# Gulf Cargo Treaty

Finance reconciles the gulf cargo treaty totals against the ledger at the end of each period.
The gulf cargo treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Finance team.
