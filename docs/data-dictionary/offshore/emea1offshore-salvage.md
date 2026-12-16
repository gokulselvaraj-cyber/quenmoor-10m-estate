# Emea1Offshore Salvage

The nightly batch picks up open emea1offshore salvage records and carries them into the bordereau extract.
Every change to a emea1offshore salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| priority | int | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Finance team.
