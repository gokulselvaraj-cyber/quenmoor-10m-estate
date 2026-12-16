# Baltic Fleet Manifest

Finance reconciles the baltic fleet manifest totals against the ledger at the end of each period.
The baltic fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| cargo class | code | 4 |
| created by | str | 12 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
