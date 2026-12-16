# Offshore Condition

Every change to a offshore condition is written to the audit table with the user id and a timestamp.
Finance reconciles the offshore condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 12 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
