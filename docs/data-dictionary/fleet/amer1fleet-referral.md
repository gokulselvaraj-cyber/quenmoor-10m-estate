# Amer1Fleet Referral

Underwriting authority limits apply to the amer1fleet referral; amounts above the limit go to a referral queue.
Finance reconciles the amer1fleet referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 16 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Underwriting team.
