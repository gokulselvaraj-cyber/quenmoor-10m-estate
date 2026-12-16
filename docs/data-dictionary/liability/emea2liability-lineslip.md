# Emea2Liability Lineslip

Every change to a emea2liability lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2liability lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 10 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
