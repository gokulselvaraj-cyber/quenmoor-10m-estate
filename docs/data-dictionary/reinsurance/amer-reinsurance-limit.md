# Amer Reinsurance Limit

Every change to a amer reinsurance limit is written to the audit table with the user id and a timestamp.
The amer reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Reinsurance team.
