# Amer1Broker Referral

Finance reconciles the amer1broker referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1broker referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| status code | code | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Finance team.
