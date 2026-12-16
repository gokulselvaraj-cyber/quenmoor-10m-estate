# Iberia1Hull Clause

Finance reconciles the iberia1hull clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1hull clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
