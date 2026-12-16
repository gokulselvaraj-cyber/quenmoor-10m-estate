# Amer Hull Clause

The nightly batch picks up open amer hull clause records and carries them into the bordereau extract.
The nightly batch picks up open amer hull clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
