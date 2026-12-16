# Iberia Reinsurance Policy

Finance reconciles the iberia reinsurance policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia reinsurance policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |
| status code | code | 3 |
| container count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Claims team.
