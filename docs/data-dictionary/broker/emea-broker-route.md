# Emea Broker Route

Finance reconciles the emea broker route totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea broker route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| created by | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
