# Nordic1Project Coverage

Underwriting authority limits apply to the nordic1project coverage; amounts above the limit go to a referral queue.
Finance reconciles the nordic1project coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| remarks | str | 120 |
| container count | int | 5 |
| line count | int | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| effective date | date | 8 |

Owner: Underwriting team.
