# Apac1Transit Referral

Finance reconciles the apac1transit referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1transit referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 16 |
| remarks | str | 120 |
| broker ref | str | 14 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Operations team.
