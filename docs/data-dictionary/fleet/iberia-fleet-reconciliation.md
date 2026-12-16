# Iberia Fleet Reconciliation

Every change to a iberia fleet reconciliation is written to the audit table with the user id and a timestamp.
The iberia fleet reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 16 |
| effective date | date | 8 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| line count | int | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
