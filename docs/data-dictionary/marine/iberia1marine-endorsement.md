# Iberia1Marine Endorsement

Finance reconciles the iberia1marine endorsement totals against the ledger at the end of each period.
Every change to a iberia1marine endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Reinsurance team.
