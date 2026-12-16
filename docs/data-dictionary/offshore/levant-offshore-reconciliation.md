# Levant Offshore Reconciliation

The levant offshore reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant offshore reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| line count | int | 5 |
| effective date | date | 8 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Underwriting team.
