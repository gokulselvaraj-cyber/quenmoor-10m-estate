# Nordic Hull Inspection

Underwriting authority limits apply to the nordic hull inspection; amounts above the limit go to a referral queue.
Finance reconciles the nordic hull inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |

Owner: Claims team.
