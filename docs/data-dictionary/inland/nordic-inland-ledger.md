# Nordic Inland Ledger

Finance reconciles the nordic inland ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic inland ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
