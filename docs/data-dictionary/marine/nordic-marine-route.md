# Nordic Marine Route

Underwriting authority limits apply to the nordic marine route; amounts above the limit go to a referral queue.
Finance reconciles the nordic marine route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
