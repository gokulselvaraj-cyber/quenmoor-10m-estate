# Iberia1Project Audit

Underwriting authority limits apply to the iberia1project audit; amounts above the limit go to a referral queue.
Finance reconciles the iberia1project audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Underwriting team.
