# Iberia Reinsurance Incident

The nightly batch picks up open iberia reinsurance incident records and carries them into the bordereau extract.
Every change to a iberia reinsurance incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Operations team.
