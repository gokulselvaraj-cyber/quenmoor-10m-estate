# Offshore Policy

Underwriting authority limits apply to the offshore policy; amounts above the limit go to a referral queue.
Finance reconciles the offshore policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Claims team.
