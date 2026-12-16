# Apac1Storage Insured

Underwriting authority limits apply to the apac1storage insured; amounts above the limit go to a referral queue.
Finance reconciles the apac1storage insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
