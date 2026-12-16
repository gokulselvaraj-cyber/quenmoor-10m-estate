# Levant Hull Settlement

Finance reconciles the levant hull settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant hull settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
