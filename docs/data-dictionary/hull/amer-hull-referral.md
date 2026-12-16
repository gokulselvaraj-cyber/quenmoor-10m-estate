# Amer Hull Referral

Finance reconciles the amer hull referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer hull referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 16 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.
