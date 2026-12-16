# Levant Marine Exclusion

Every change to a levant marine exclusion is written to the audit table with the user id and a timestamp.
Every change to a levant marine exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Claims team.
