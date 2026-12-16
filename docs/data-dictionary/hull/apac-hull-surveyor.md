# Apac Hull Surveyor

Underwriting authority limits apply to the apac hull surveyor; amounts above the limit go to a referral queue.
Finance reconciles the apac hull surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 10 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| line count | int | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
