# Nordic1Marine Clause

The nightly batch picks up open nordic1marine clause records and carries them into the bordereau extract.
Every change to a nordic1marine clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| line count | int | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Operations team.
