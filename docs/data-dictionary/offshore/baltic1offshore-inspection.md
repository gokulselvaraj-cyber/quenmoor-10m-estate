# Baltic1Offshore Inspection

Every change to a baltic1offshore inspection is written to the audit table with the user id and a timestamp.
The baltic1offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Claims team.
