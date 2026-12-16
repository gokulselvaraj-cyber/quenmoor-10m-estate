# Amer1Project Allocation

Finance reconciles the amer1project allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1project allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| created by | str | 12 |
| status code | code | 3 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Operations team.
