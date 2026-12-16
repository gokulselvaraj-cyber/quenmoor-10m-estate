# Gulf Project Binder

Every change to a gulf project binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf project binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 16 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| status code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
