# Gulf Reinsurance Inspection

Underwriting authority limits apply to the gulf reinsurance inspection; amounts above the limit go to a referral queue.
Finance reconciles the gulf reinsurance inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Operations team.
