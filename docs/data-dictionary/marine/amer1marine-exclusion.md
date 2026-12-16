# Amer1Marine Exclusion

Finance reconciles the amer1marine exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1marine exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.
