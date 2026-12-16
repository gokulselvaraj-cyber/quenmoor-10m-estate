# Iberia Reinsurance Exclusion

Every change to a iberia reinsurance exclusion is written to the audit table with the user id and a timestamp.
The iberia reinsurance exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| settlement date | date | 8 |

Owner: Operations team.
