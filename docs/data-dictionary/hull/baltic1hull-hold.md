# Baltic1Hull Hold

The baltic1hull hold is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 16 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
