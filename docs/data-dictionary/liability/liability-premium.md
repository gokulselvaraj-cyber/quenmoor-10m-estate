# Liability Premium

The nightly batch picks up open liability premium records and carries them into the bordereau extract.
Every change to a liability premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| line count | int | 5 |
| created by | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Operations team.
