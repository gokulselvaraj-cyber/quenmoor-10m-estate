# Iberia Offshore Referral

Underwriting authority limits apply to the iberia offshore referral; amounts above the limit go to a referral queue.
Finance reconciles the iberia offshore referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 10 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Claims team.
