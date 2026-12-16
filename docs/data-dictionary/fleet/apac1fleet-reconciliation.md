# Apac1Fleet Reconciliation

Every change to a apac1fleet reconciliation is written to the audit table with the user id and a timestamp.
Every change to a apac1fleet reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
