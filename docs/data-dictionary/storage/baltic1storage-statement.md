# Baltic1Storage Statement

Finance reconciles the baltic1storage statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1storage statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Finance team.
