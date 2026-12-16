# Amer Transit Container

Finance reconciles the amer transit container totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer transit container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| priority | int | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Operations team.
