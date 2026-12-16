# Amer Marine Ledger

Finance reconciles the amer marine ledger totals against the ledger at the end of each period.
Every change to a amer marine ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 16 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Operations team.
