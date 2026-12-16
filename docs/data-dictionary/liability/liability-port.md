# Liability Port

Every change to a liability port is written to the audit table with the user id and a timestamp.
Finance reconciles the liability port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| quantity | int | 9 |
| effective date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| line count | int | 5 |

Owner: Claims team.
