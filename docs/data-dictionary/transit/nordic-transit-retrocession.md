# Nordic Transit Retrocession

Every change to a nordic transit retrocession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic transit retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Reinsurance team.
