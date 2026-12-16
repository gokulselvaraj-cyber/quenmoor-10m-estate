# Baltic1Offshore Bordereau

Every change to a baltic1offshore bordereau is written to the audit table with the user id and a timestamp.
The baltic1offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| container count | int | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
