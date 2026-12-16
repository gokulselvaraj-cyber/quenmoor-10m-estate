# Nordic Reinsurance Surveyor

Underwriting authority limits apply to the nordic reinsurance surveyor; amounts above the limit go to a referral queue.
Finance reconciles the nordic reinsurance surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| country code | code | 2 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| quantity | int | 9 |
| container count | int | 5 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Operations team.
