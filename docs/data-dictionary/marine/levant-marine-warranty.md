# Levant Marine Warranty

Every change to a levant marine warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant marine warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| currency code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
