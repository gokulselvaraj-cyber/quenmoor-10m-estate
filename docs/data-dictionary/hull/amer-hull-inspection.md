# Amer Hull Inspection

Every change to a amer hull inspection is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer hull inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| priority | int | 3 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Operations team.
