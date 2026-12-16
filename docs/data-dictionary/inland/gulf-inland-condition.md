# Gulf Inland Condition

Finance reconciles the gulf inland condition totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf inland condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Operations team.
