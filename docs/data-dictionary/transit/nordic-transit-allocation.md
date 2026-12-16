# Nordic Transit Allocation

Underwriting authority limits apply to the nordic transit allocation; amounts above the limit go to a referral queue.
Finance reconciles the nordic transit allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Operations team.
