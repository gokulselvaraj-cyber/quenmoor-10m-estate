# Iberia Project Excess

Finance reconciles the iberia project excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia project excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Underwriting team.
