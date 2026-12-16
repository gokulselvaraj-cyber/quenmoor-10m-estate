# Levant Offshore Treaty

Finance reconciles the levant offshore treaty totals against the ledger at the end of each period.
Every change to a levant offshore treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| remarks | str | 120 |
| status code | code | 3 |
| priority | int | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Operations team.
