# Gulf Offshore Slip

The gulf offshore slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Reinsurance team.
