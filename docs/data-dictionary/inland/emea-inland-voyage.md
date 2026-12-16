# Emea Inland Voyage

The nightly batch picks up open emea inland voyage records and carries them into the bordereau extract.
Every change to a emea inland voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| priority | int | 3 |
| settlement date | date | 8 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |

Owner: Claims team.
