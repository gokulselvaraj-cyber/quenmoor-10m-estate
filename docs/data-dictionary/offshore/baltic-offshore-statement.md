# Baltic Offshore Statement

The baltic offshore statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic offshore statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Finance team.
