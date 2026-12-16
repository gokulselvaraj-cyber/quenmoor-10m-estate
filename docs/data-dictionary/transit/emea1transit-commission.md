# Emea1Transit Commission

Underwriting authority limits apply to the emea1transit commission; amounts above the limit go to a referral queue.
Finance reconciles the emea1transit commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| effective date | date | 8 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Claims team.
