# Gulf Storage Inspection

Underwriting authority limits apply to the gulf storage inspection; amounts above the limit go to a referral queue.
Finance reconciles the gulf storage inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 10 |
| country code | code | 2 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Reinsurance team.
