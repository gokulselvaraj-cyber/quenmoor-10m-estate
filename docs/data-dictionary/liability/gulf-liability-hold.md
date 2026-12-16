# Gulf Liability Hold

The gulf liability hold is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf liability hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
