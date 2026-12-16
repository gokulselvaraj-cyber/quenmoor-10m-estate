# Apac Transit Renewal

Every change to a apac transit renewal is written to the audit table with the user id and a timestamp.
The apac transit renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| country code | code | 2 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Operations team.
