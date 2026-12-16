# Nordic Hull Quote

Finance reconciles the nordic hull quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic hull quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 16 |
| sum insured | dec | 15 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Reinsurance team.
