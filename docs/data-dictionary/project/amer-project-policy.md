# Amer Project Policy

Every change to a amer project policy is written to the audit table with the user id and a timestamp.
The amer project policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 10 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Claims team.
