# Iberia Reinsurance Surveyor

Every change to a iberia reinsurance surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia reinsurance surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
