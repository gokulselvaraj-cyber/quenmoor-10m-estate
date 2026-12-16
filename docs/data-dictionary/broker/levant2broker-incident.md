# Levant2Broker Incident

The levant2broker incident is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2broker incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| peril code | code | 4 |
| net amount | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Claims team.
