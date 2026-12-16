# Gulf Reinsurance Manifest

Every change to a gulf reinsurance manifest is written to the audit table with the user id and a timestamp.
The gulf reinsurance manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Operations team.
