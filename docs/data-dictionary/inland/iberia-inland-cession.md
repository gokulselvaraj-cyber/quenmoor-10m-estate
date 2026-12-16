# Iberia Inland Cession

The nightly batch picks up open iberia inland cession records and carries them into the bordereau extract.
Every change to a iberia inland cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| created by | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Claims team.
