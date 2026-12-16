# Gulf1Offshore Container

The nightly batch picks up open gulf1offshore container records and carries them into the bordereau extract.
Every change to a gulf1offshore container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| port of discharge | str | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Operations team.
