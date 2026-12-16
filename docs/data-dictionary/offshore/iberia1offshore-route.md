# Iberia1Offshore Route

Finance reconciles the iberia1offshore route totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1offshore route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
