# Gulf Inland Claim

Finance reconciles the gulf inland claim totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf inland claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Operations team.
