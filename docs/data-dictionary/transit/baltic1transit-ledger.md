# Baltic1Transit Ledger

The baltic1transit ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1transit ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
