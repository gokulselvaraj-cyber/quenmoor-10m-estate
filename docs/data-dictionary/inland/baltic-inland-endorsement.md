# Baltic Inland Endorsement

The baltic inland endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic inland endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| status code | code | 3 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Operations team.
