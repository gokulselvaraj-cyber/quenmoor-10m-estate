# Nordic Reinsurance Binder

The nordic reinsurance binder is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic reinsurance binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |

Owner: Claims team.
