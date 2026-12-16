# Gulf1Project Accumulation

Finance reconciles the gulf1project accumulation totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1project accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Underwriting team.
