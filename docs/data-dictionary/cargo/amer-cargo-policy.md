# Amer Cargo Policy

Every change to a amer cargo policy is written to the audit table with the user id and a timestamp.
Finance reconciles the amer cargo policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Operations team.
