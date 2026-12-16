# Iberia1Fleet Retrocession

Finance reconciles the iberia1fleet retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1fleet retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| created by | str | 12 |
| insured name | str | 60 |
| port of loading | str | 5 |
| line count | int | 5 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Claims team.
