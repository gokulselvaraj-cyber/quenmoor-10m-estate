# Levant2Reinsurance Deductible

Finance reconciles the levant2reinsurance deductible totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2reinsurance deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Finance team.
