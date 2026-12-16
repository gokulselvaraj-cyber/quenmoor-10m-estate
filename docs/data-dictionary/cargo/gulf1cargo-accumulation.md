# Gulf1Cargo Accumulation

Underwriting authority limits apply to the gulf1cargo accumulation; amounts above the limit go to a referral queue.
Finance reconciles the gulf1cargo accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 12 |
| container count | int | 5 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Underwriting team.
