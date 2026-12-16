# Amer Fleet Reconciliation

Every change to a amer fleet reconciliation is written to the audit table with the user id and a timestamp.
Every change to a amer fleet reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Reinsurance team.
