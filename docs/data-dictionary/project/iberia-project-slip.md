# Iberia Project Slip

The nightly batch picks up open iberia project slip records and carries them into the bordereau extract.
Every change to a iberia project slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 10 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Claims team.
