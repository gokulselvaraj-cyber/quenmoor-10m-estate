# Baltic Project Accumulation

The baltic project accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic project accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Underwriting team.
