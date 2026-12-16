# Levant2Fleet Voyage

Finance reconciles the levant2fleet voyage totals against the ledger at the end of each period.
Every change to a levant2fleet voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| expiry date | date | 8 |
| container count | int | 5 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |

Owner: Claims team.
