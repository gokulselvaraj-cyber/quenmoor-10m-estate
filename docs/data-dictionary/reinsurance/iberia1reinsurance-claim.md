# Iberia1Reinsurance Claim

Every change to a iberia1reinsurance claim is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1reinsurance claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Claims team.
