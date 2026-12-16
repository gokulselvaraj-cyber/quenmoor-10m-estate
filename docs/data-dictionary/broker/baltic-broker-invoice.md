# Baltic Broker Invoice

The baltic broker invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic broker invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
