# Broker Lineslip

The nightly batch picks up open broker lineslip records and carries them into the bordereau extract.
Every change to a broker lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |
| quantity | int | 9 |
| currency code | code | 3 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
