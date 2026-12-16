# Gulf Project Exclusion

Finance reconciles the gulf project exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf project exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 10 |
| quantity | int | 9 |
| container count | int | 5 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |

Owner: Operations team.
