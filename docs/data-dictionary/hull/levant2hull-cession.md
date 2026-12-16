# Levant2Hull Cession

Every change to a levant2hull cession is written to the audit table with the user id and a timestamp.
The levant2hull cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| quantity | int | 9 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
