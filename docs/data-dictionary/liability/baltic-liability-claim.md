# Baltic Liability Claim

Finance reconciles the baltic liability claim totals against the ledger at the end of each period.
The baltic liability claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 16 |
| expiry date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Underwriting team.
