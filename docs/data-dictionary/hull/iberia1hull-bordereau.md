# Iberia1Hull Bordereau

Every change to a iberia1hull bordereau is written to the audit table with the user id and a timestamp.
Every change to a iberia1hull bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Claims team.
