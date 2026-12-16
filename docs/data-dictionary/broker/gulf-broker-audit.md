# Gulf Broker Audit

Finance reconciles the gulf broker audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf broker audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
