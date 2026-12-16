# Apac1Liability Instalment

Finance reconciles the apac1liability instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1liability instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
