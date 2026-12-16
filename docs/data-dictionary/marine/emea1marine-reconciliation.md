# Emea1Marine Reconciliation

Every change to a emea1marine reconciliation is written to the audit table with the user id and a timestamp.
Every change to a emea1marine reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
