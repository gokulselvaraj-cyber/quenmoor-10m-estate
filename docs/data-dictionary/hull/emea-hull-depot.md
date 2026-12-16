# Emea Hull Depot

Finance reconciles the emea hull depot totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea hull depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| country code | code | 2 |
| created ts | ts | 26 |
| effective date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Operations team.
