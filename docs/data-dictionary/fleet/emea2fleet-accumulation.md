# Emea2Fleet Accumulation

Underwriting authority limits apply to the emea2fleet accumulation; amounts above the limit go to a referral queue.
Finance reconciles the emea2fleet accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| settlement date | date | 8 |
| currency code | code | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Finance team.
