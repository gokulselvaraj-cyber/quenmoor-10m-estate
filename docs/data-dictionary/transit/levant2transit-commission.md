# Levant2Transit Commission

Underwriting authority limits apply to the levant2transit commission; amounts above the limit go to a referral queue.
Finance reconciles the levant2transit commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
