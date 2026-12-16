# Iberia Offshore Voyage

Underwriting authority limits apply to the iberia offshore voyage; amounts above the limit go to a referral queue.
Finance reconciles the iberia offshore voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Operations team.
