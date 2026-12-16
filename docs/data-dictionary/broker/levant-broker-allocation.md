# Levant Broker Allocation

Finance reconciles the levant broker allocation totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant broker allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| country code | code | 2 |
| line count | int | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Operations team.
