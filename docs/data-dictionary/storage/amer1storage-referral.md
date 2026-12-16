# Amer1Storage Referral

Finance reconciles the amer1storage referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1storage referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
