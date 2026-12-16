# Levant2Fleet Adjuster

Finance reconciles the levant2fleet adjuster totals against the ledger at the end of each period.
Every change to a levant2fleet adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| container count | int | 5 |

Owner: Reinsurance team.
