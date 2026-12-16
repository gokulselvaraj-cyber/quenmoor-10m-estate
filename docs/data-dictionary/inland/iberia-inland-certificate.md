# Iberia Inland Certificate

Every change to a iberia inland certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia inland certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| container count | int | 5 |
| contact email | str | 80 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Reinsurance team.
