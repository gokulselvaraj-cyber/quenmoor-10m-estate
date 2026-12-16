# Emea2Offshore Route

The nightly batch picks up open emea2offshore route records and carries them into the bordereau extract.
The emea2offshore route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 16 |
| priority | int | 3 |
| cargo class | code | 4 |
| line count | int | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created by | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| broker ref | str | 14 |

Owner: Operations team.
