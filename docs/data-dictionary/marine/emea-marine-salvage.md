# Emea Marine Salvage

Underwriting authority limits apply to the emea marine salvage; amounts above the limit go to a referral queue.
Finance reconciles the emea marine salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Operations team.
