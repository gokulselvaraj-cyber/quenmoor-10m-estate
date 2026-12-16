# Gulf Cargo Claim

Underwriting authority limits apply to the gulf cargo claim; amounts above the limit go to a referral queue.
Finance reconciles the gulf cargo claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 10 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| status code | code | 3 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Operations team.
