# Gulf Liability Cession

Finance reconciles the gulf liability cession totals against the ledger at the end of each period.
The gulf liability cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 10 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Finance team.
