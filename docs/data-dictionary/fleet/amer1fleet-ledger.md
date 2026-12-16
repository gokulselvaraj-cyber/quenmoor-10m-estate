# Amer1Fleet Ledger

Finance reconciles the amer1fleet ledger totals against the ledger at the end of each period.
Every change to a amer1fleet ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| country code | code | 2 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
