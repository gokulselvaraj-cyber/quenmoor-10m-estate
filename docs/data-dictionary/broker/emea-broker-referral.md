# Emea Broker Referral

Underwriting authority limits apply to the emea broker referral; amounts above the limit go to a referral queue.
Finance reconciles the emea broker referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |

Owner: Claims team.
