# Nordic Storage Inspection

Finance reconciles the nordic storage inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic storage inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| storage ref | str | 16 |
| container count | int | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
