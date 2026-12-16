# Hull Allocation

Finance reconciles the hull allocation totals against the ledger at the end of each period.
The hull allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 12 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Reinsurance team.
