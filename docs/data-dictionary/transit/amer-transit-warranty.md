# Amer Transit Warranty

Every change to a amer transit warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer transit warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 16 |
| container count | int | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Operations team.
