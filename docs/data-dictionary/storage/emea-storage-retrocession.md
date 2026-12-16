# Emea Storage Retrocession

Every change to a emea storage retrocession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea storage retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| settlement date | date | 8 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| created by | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |

Owner: Operations team.
