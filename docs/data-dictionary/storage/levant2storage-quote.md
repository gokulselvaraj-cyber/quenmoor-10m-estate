# Levant2Storage Quote

Finance reconciles the levant2storage quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2storage quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| country code | code | 2 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
