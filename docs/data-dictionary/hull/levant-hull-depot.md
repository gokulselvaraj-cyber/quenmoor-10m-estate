# Levant Hull Depot

Every change to a levant hull depot is written to the audit table with the user id and a timestamp.
Finance reconciles the levant hull depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 10 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
