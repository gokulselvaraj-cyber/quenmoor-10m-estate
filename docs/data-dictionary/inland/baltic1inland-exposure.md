# Baltic1Inland Exposure

Underwriting authority limits apply to the baltic1inland exposure; amounts above the limit go to a referral queue.
Finance reconciles the baltic1inland exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
