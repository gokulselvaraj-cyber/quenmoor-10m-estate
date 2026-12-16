# Iberia Storage Claim

Finance reconciles the iberia storage claim totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia storage claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| contact email | str | 80 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Underwriting team.
