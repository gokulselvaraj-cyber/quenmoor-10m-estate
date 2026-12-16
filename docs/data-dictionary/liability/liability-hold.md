# Liability Hold

Every change to a liability hold is written to the audit table with the user id and a timestamp.
Every change to a liability hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| vessel name | str | 40 |

Owner: Underwriting team.
