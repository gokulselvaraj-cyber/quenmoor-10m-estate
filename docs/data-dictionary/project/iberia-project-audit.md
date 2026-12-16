# Iberia Project Audit

Every change to a iberia project audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia project audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
