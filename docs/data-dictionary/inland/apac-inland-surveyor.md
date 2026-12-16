# Apac Inland Surveyor

Underwriting authority limits apply to the apac inland surveyor; amounts above the limit go to a referral queue.
Finance reconciles the apac inland surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Claims team.
