# Baltic Offshore Allocation

Underwriting authority limits apply to the baltic offshore allocation; amounts above the limit go to a referral queue.
Finance reconciles the baltic offshore allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
