# Baltic1Broker Bordereau

Every change to a baltic1broker bordereau is written to the audit table with the user id and a timestamp.
The baltic1broker bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| container count | int | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
