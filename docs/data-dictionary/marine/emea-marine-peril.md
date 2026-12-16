# Emea Marine Peril

Finance reconciles the emea marine peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea marine peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| line count | int | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.
