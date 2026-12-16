# Baltic1Liability Document

Finance reconciles the baltic1liability document totals against the ledger at the end of each period.
The baltic1liability document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 16 |
| created by | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| vessel name | str | 40 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
