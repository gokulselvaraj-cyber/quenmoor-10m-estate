# Emea1Hull Deductible

Finance reconciles the emea1hull deductible totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1hull deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |
| currency code | code | 3 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |

Owner: Claims team.
