# Amer1Hull Peril

Underwriting authority limits apply to the amer1hull peril; amounts above the limit go to a referral queue.
Finance reconciles the amer1hull peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| line count | int | 5 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
