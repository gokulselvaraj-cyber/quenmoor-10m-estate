# Iberia Broker Endorsement

Finance reconciles the iberia broker endorsement totals against the ledger at the end of each period.
Every change to a iberia broker endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Operations team.
