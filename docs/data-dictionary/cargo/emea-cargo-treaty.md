# Emea Cargo Treaty

Underwriting authority limits apply to the emea cargo treaty; amounts above the limit go to a referral queue.
Finance reconciles the emea cargo treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 10 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Finance team.
