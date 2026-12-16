# Nordic1Broker Hold

Underwriting authority limits apply to the nordic1broker hold; amounts above the limit go to a referral queue.
Finance reconciles the nordic1broker hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| quantity | int | 9 |
| country code | code | 2 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Finance team.
