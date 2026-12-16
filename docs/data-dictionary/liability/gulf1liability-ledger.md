# Gulf1Liability Ledger

The gulf1liability ledger is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1liability ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
