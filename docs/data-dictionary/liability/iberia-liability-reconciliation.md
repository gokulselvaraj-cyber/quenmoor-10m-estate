# Iberia Liability Reconciliation

The iberia liability reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia liability reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| voyage ref | str | 16 |

Owner: Operations team.
