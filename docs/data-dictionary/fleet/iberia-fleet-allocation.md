# Iberia Fleet Allocation

Every change to a iberia fleet allocation is written to the audit table with the user id and a timestamp.
Every change to a iberia fleet allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 16 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| contact email | str | 80 |

Owner: Underwriting team.
