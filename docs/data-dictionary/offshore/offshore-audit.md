# Offshore Audit

Finance reconciles the offshore audit totals against the ledger at the end of each period.
The nightly batch picks up open offshore audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| priority | int | 3 |
| quantity | int | 9 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| currency code | code | 3 |
| deductible amount | dec | 15 |

Owner: Claims team.
