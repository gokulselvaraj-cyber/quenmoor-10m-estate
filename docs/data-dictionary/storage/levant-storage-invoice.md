# Levant Storage Invoice

Every change to a levant storage invoice is written to the audit table with the user id and a timestamp.
The levant storage invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Operations team.
