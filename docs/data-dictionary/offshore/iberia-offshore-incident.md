# Iberia Offshore Incident

Underwriting authority limits apply to the iberia offshore incident; amounts above the limit go to a referral queue.
Finance reconciles the iberia offshore incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| line count | int | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Reinsurance team.
