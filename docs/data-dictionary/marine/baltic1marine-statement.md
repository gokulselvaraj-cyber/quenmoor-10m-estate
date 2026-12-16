# Baltic1Marine Statement

Every change to a baltic1marine statement is written to the audit table with the user id and a timestamp.
The baltic1marine statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 10 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| container count | int | 5 |

Owner: Claims team.
