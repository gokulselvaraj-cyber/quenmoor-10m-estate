# Gulf Offshore Incident

Every change to a gulf offshore incident is written to the audit table with the user id and a timestamp.
The gulf offshore incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| priority | int | 3 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Reinsurance team.
