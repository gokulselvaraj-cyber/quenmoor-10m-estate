# Apac Inland Voyage

Finance reconciles the apac inland voyage totals against the ledger at the end of each period.
The apac inland voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |

Owner: Underwriting team.
