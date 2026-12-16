# Baltic1Hull Manifest

Every change to a baltic1hull manifest is written to the audit table with the user id and a timestamp.
The baltic1hull manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |

Owner: Claims team.
