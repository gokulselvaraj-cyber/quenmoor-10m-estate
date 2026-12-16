# Gulf Project Retrocession

Every change to a gulf project retrocession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf project retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
