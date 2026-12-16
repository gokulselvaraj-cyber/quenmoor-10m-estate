# Levant2Hull Adjuster

Every change to a levant2hull adjuster is written to the audit table with the user id and a timestamp.
The levant2hull adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |
| currency code | code | 3 |

Owner: Claims team.
