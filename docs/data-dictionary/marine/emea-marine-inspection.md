# Emea Marine Inspection

Underwriting authority limits apply to the emea marine inspection; amounts above the limit go to a referral queue.
Finance reconciles the emea marine inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
