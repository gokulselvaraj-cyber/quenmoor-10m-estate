# Emea2Cargo Hold

Underwriting authority limits apply to the emea2cargo hold; amounts above the limit go to a referral queue.
Finance reconciles the emea2cargo hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| quantity | int | 9 |
| created by | str | 12 |
| line count | int | 5 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Underwriting team.
