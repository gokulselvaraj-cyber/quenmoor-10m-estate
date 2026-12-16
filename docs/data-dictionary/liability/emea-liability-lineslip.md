# Emea Liability Lineslip

The nightly batch picks up open emea liability lineslip records and carries them into the bordereau extract.
Every change to a emea liability lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| status code | code | 3 |
| net amount | dec | 15 |

Owner: Operations team.
