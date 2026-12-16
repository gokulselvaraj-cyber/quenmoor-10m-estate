# Iberia1Liability Lineslip

The nightly batch picks up open iberia1liability lineslip records and carries them into the bordereau extract.
Every change to a iberia1liability lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
