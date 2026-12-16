# Baltic1Reinsurance Retrocession

The nightly batch picks up open baltic1reinsurance retrocession records and carries them into the bordereau extract.
Every change to a baltic1reinsurance retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| country code | code | 2 |

Owner: Reinsurance team.
