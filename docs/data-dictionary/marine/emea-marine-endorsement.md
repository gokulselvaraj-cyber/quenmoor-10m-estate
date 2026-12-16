# Emea Marine Endorsement

Underwriting authority limits apply to the emea marine endorsement; amounts above the limit go to a referral queue.
Finance reconciles the emea marine endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Finance team.
