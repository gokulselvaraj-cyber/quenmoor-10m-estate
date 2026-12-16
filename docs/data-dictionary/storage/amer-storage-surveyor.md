# Amer Storage Surveyor

Underwriting authority limits apply to the amer storage surveyor; amounts above the limit go to a referral queue.
Finance reconciles the amer storage surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 10 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
