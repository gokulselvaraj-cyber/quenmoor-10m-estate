# Apac Marine Bordereau

Every change to a apac marine bordereau is written to the audit table with the user id and a timestamp.
Every change to a apac marine bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| container count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| expiry date | date | 8 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Claims team.
