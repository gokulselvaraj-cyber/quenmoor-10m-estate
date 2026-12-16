# Emea2Hull Condition

The emea2hull condition is created when the broker binds cover and is closed once the final settlement is posted.
The emea2hull condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Claims team.
