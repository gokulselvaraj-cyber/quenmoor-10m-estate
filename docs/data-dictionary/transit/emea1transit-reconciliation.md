# Emea1Transit Reconciliation

Every change to a emea1transit reconciliation is written to the audit table with the user id and a timestamp.
The emea1transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| quantity | int | 9 |
| sum insured | dec | 15 |

Owner: Claims team.
