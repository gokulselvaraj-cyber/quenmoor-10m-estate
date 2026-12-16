# Iberia1Fleet Manifest

Underwriting authority limits apply to the iberia1fleet manifest; amounts above the limit go to a referral queue.
Finance reconciles the iberia1fleet manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| priority | int | 3 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Finance team.
