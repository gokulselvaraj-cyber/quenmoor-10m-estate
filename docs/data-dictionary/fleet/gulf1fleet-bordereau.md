# Gulf1Fleet Bordereau

Every change to a gulf1fleet bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1fleet bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Finance team.
