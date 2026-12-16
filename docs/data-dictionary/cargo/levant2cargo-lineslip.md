# Levant2Cargo Lineslip

Every change to a levant2cargo lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2cargo lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| created by | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Finance team.
