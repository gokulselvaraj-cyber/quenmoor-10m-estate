# Iberia Cargo Document

Every change to a iberia cargo document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia cargo document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 10 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Operations team.
