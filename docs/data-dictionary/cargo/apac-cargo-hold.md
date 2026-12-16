# Apac Cargo Hold

Underwriting authority limits apply to the apac cargo hold; amounts above the limit go to a referral queue.
Finance reconciles the apac cargo hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| cargo class | code | 4 |

Owner: Underwriting team.
