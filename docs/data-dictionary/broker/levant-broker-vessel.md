# Levant Broker Vessel

Finance reconciles the levant broker vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant broker vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Reinsurance team.
