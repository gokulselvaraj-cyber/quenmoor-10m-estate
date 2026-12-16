# Amer1Project Renewal

Finance reconciles the amer1project renewal totals against the ledger at the end of each period.
Every change to a amer1project renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.
