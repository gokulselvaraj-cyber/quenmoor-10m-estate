# Iberia1Liability Vessel

The nightly batch picks up open iberia1liability vessel records and carries them into the bordereau extract.
Every change to a iberia1liability vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| status code | code | 3 |
| created ts | ts | 26 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Finance team.
