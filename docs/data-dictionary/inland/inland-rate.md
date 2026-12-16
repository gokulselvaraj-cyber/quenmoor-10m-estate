# Inland Rate

Every change to a inland rate is written to the audit table with the user id and a timestamp.
The inland rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| priority | int | 3 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| peril code | code | 4 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| updated ts | ts | 26 |

Owner: Underwriting team.
