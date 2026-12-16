# Nordic Hull Invoice

Finance reconciles the nordic hull invoice totals against the ledger at the end of each period.
Finance reconciles the nordic hull invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
