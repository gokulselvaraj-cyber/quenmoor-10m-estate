# Nordic1Hull Slip

Every change to a nordic1hull slip is written to the audit table with the user id and a timestamp.
The nordic1hull slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Underwriting team.
