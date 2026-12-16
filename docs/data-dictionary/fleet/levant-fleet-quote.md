# Levant Fleet Quote

Every change to a levant fleet quote is written to the audit table with the user id and a timestamp.
The levant fleet quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| created by | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |

Owner: Claims team.
