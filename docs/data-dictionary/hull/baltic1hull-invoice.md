# Baltic1Hull Invoice

The baltic1hull invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| created by | str | 12 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
