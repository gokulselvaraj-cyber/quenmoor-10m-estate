# Iberia Liability Audit

The nightly batch picks up open iberia liability audit records and carries them into the bordereau extract.
Finance reconciles the iberia liability audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| quantity | int | 9 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Operations team.
