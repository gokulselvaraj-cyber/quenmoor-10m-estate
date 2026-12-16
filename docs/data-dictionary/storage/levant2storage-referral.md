# Levant2Storage Referral

Underwriting authority limits apply to the levant2storage referral; amounts above the limit go to a referral queue.
Finance reconciles the levant2storage referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Underwriting team.
