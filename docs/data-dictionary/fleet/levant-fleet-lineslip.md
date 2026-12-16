# Levant Fleet Lineslip

The nightly batch picks up open levant fleet lineslip records and carries them into the bordereau extract.
Every change to a levant fleet lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| line count | int | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.
