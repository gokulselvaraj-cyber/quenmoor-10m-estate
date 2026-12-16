# Apac Offshore Exposure

Finance reconciles the apac offshore exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac offshore exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |

Owner: Operations team.
