# Emea1Project Clause

Underwriting authority limits apply to the emea1project clause; amounts above the limit go to a referral queue.
Finance reconciles the emea1project clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Underwriting team.
