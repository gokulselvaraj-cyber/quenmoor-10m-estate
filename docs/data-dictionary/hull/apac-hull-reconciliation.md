# Apac Hull Reconciliation

Every change to a apac hull reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac hull reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Reinsurance team.
