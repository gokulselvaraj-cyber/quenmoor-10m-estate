# Baltic1Storage Cession

Finance reconciles the baltic1storage cession totals against the ledger at the end of each period.
The baltic1storage cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 12 |
| created by | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| currency code | code | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |

Owner: Reinsurance team.
