# Baltic Hull Accumulation

Finance reconciles the baltic hull accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic hull accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |

Owner: Underwriting team.
