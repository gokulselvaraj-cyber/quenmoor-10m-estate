# Emea Cargo Referral

Finance reconciles the emea cargo referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea cargo referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Operations team.
