# Emea Transit Quote

Finance reconciles the emea transit quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea transit quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 10 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |
| peril code | code | 4 |
| quantity | int | 9 |
| priority | int | 3 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
