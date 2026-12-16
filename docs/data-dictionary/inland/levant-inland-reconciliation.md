# Levant Inland Reconciliation

The nightly batch picks up open levant inland reconciliation records and carries them into the bordereau extract.
Every change to a levant inland reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| vessel name | str | 40 |
| country code | code | 2 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Claims team.
